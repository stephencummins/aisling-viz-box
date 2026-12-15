// ELEGOO 3.5" SPI screen driver, written from the ILI9486 and XPT2046 datasheets.
//
// The ILI9486 sits on a 16-bit parallel bus fed by shift registers, so every SPI transfer is a 16-bit word:
// a command or parameter goes out as 0x00nn, a pixel as one RGB565 word. RS (D/C) is a GPIO and may only
// change while the SPI is idle.
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hot.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "lcd.h"
#include "font5x7.h"
#include "tone.h"
#include "look.h"

// Header pin -> RP2350 GPIO, from the board's silkscreen.
#define PIN_SCK    10 // pin 23
#define PIN_MOSI   11 // pin 19
#define PIN_MISO   12 // pin 21
#define PIN_DC     24 // pin 18, LCD RS
#define PIN_RST    25 // pin 22
#define PIN_LCD_CS  8 // pin 24
#define PIN_TP_CS   7 // pin 26
#define PIN_TP_IRQ 17 // pin 11, low while touched

#define LCD_SPI spi1
#define LCD_HZ  (LCD_START_MHZ * 1000 * 1000)   // clk_peri / 6, exactly (lcd.h)
#define TP_HZ   (1 * 1000 * 1000)   // the XPT2046 is good to about 2 MHz

// Memory access control: MV swaps rows and columns for landscape; 0x08 selects BGR order.
// If the picture comes out mirrored or upside down, this is the byte to change (MX 0x40, MY 0x80).
// (test 15) VIZ_FLIP turns the picture half a turn: MX and MY both. Without it the picture's top is along the
// header's edge and the cables leave from under its bottom edge, so a box standing with its cables behind it shows
// the picture upside down. With it the top is along the cables' edge. The touch turns with it (touch_screen).
#ifndef VIZ_FLIP
#define VIZ_FLIP 0
#endif
#ifndef VIZ_MADCTL
#if VIZ_FLIP
#define VIZ_MADCTL 0xE8
#else
#define VIZ_MADCTL 0x28
#endif
#endif

// Pixels go out by DMA on a fixed channel. PIO-USB claims channel 0 for itself (and panics if it is taken),
// and it starts on core 1 at a time of its own, so this one is chosen high rather than claimed as "unused".
#define LCD_DMA_CH 11

static uint32_t lcd_baud;
static bool pushing;

static inline void dc(bool data) { gpio_put(PIN_DC, data); }
static inline void lcd_cs(bool sel) { gpio_put(PIN_LCD_CS, !sel); }

static void HOT(cmd)(uint8_t c, const uint8_t *params, size_t n) {
    uint16_t w = c;
    lcd_cs(true);
    dc(false);
    spi_write16_blocking(LCD_SPI, &w, 1);
    dc(true);
    for (size_t i = 0; i < n; i++) {
        w = params[i];
        spi_write16_blocking(LCD_SPI, &w, 1);
    }
    lcd_cs(false);
}

static void HOT(window)(int x, int y, int w, int h) {
    uint16_t x1 = (uint16_t)(x + w - 1), y1 = (uint16_t)(y + h - 1);
    uint8_t ca[4] = {(uint8_t)(x >> 8), (uint8_t)x, (uint8_t)(x1 >> 8), (uint8_t)x1};
    uint8_t pa[4] = {(uint8_t)(y >> 8), (uint8_t)y, (uint8_t)(y1 >> 8), (uint8_t)y1};
    cmd(0x2A, ca, 4); // column address set
    cmd(0x2B, pa, 4); // page address set
}

// Starts a RAM write into the current window and leaves the screen selected for pixels.
static void HOT(ram_write_begin)(void) {
    uint16_t w = 0x2C;
    lcd_cs(true);
    dc(false);
    spi_write16_blocking(LCD_SPI, &w, 1);
    dc(true);
}

static void HOT(ram_write_end)(void) { lcd_cs(false); }

// ---------------------------------------------------------------- the panel's analogue settings

// Test 2 sent none of these, and the picture came out with only level 0 dark: every other level near full
// brightness. The chip's power-on gamma values are "TBD" in the datasheet, and test 3 found the same commands can
// bring it up looking different from one start to the next. So test 4 sends a gamma curve at every start-up
// (lcd_init's start), and after every hardware reset.
static panel_t panel_now;

const uint8_t PANEL_GAMMA_LEVEL[PANEL_GAMMA_FIELDS] = {0, 1, 2, 4, 6, 13, 20, 27, 36, 43, 50, 57, 59, 61, 62, 63};
// VP0 and VP63: the datasheet's register page (8.2.77) gives them 5 bits, its command list 4 with bit 4 fixed at 0.
// Taken as 4, so bit 4 is never written.
const uint8_t PANEL_GAMMA_BITS[PANEL_GAMMA_FIELDS] = {4, 6, 6, 4, 5, 4, 7, 4, 4, 7, 4, 5, 4, 6, 6, 4};

// E0h/E1h, 15 parameters: VP0, VP1, VP2, VP4, VP6, VP13, VP20, then VP36 (high nibble) with VP27 (low nibble),
// then VP43, VP50, VP57, VP59, VP61, VP62, VP63.
void lcd_gamma_bytes(const uint8_t *g, uint8_t out[15]) {
    int j = 0;
    for (int i = 0; i < PANEL_GAMMA_FIELDS; i++) {
        uint8_t v = (uint8_t)(g[i] & ((1u << PANEL_GAMMA_BITS[i]) - 1));
        if (i == 7) { out[j] = v; continue; }                       // VP27: the low nibble, VP36 joins it
        if (i == 8) { out[j++] |= (uint8_t)(v << 4); continue; }    // VP36: the high nibble
        out[j++] = v;
    }
}

static void send_panel(const panel_t *p) {
    if (p->vrh_set) {
        uint8_t v = p->vrh & 0x1F;
        if (!v) v = 1;                               // 0 is "halt", the output off
        const uint8_t pw[2] = {v, v};                // VRH1 (positive gamma), VRH2 (negative)
        cmd(0xC0, pw, 2);
    }
    if (p->vcom_set) {
        uint8_t v = p->vcm > 0x80 ? 0x80 : p->vcm;  // 0x81-0xFE inhibited, 0xFF halt
        const uint8_t vc[3] = {0x00, v, 0x80};       // nVM is read-only (a dummy here), VCM_REG, VCM_REG_EN = 1
        cmd(0xC5, vc, 3);
    }
    if (p->gamma_set) {
        uint8_t g[15];
        lcd_gamma_bytes(p->gamma, g);
        cmd(0xE0, g, 15);                            // positive polarity
        cmd(0xE1, g, 15);                            // negative polarity, the same curve
    }
}

// Hardware reset and every setting, at whatever SPI speed is set; leaves the screen black and on.
static void setup(void) {
    // Hardware reset, then the datasheet's waits.
    gpio_put(PIN_RST, 1);
    sleep_ms(5);
    gpio_put(PIN_RST, 0);
    sleep_ms(20);
    gpio_put(PIN_RST, 1);
    sleep_ms(150);

    cmd(0x01, NULL, 0);            // software reset
    sleep_ms(150);
    cmd(0x11, NULL, 0);            // sleep out
    sleep_ms(150);
    const uint8_t pix = 0x55;      // 16 bits a pixel
    cmd(0x3A, &pix, 1);
    const uint8_t mad = VIZ_MADCTL;
    cmd(0x36, &mad, 1);
    send_panel(&panel_now);
    cmd(0x20, NULL, 0);            // inversion off
    cmd(0x13, NULL, 0);            // normal display mode
    lcd_fill_rect(0, 0, LCD_W, LCD_H, C_BLACK);
    cmd(0x29, NULL, 0);            // display on
    sleep_ms(20);
}

uint32_t lcd_init(const panel_t *start) {
    panel_now = *start;
    gpio_init(PIN_LCD_CS); gpio_set_dir(PIN_LCD_CS, GPIO_OUT); gpio_put(PIN_LCD_CS, 1);
    gpio_init(PIN_TP_CS);  gpio_set_dir(PIN_TP_CS, GPIO_OUT);  gpio_put(PIN_TP_CS, 1);
    gpio_init(PIN_DC);     gpio_set_dir(PIN_DC, GPIO_OUT);     gpio_put(PIN_DC, 1);
    gpio_init(PIN_RST);    gpio_set_dir(PIN_RST, GPIO_OUT);    gpio_put(PIN_RST, 1);
    gpio_init(PIN_TP_IRQ); gpio_set_dir(PIN_TP_IRQ, GPIO_IN);  gpio_pull_up(PIN_TP_IRQ);

    lcd_baud = spi_init(LCD_SPI, LCD_HZ);
    spi_set_format(LCD_SPI, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);

    setup();
    return lcd_baud;
}

bool lcd_panel_set(const panel_t *p) {
    lcd_push_wait();
    bool undo = (panel_now.vcom_set && !p->vcom_set) || (panel_now.vrh_set && !p->vrh_set) ||
                (panel_now.gamma_set && !p->gamma_set);
    panel_now = *p;
    if (undo) {
        setup();
        return true;
    }
    send_panel(&panel_now);
    return false;
}

const panel_t *lcd_panel(void) { return &panel_now; }

// (test 31) The row a flat colour is sent from is the start of lcd_text's cell, further down: the two are never
// in use together, and the box has no RAM to spare for both.
static uint16_t cell[48 * 64];   // a character at scale 8 (PERFORM's flash); 4 was the most before it
#define line cell

// (test 17) The look: every flat colour is turned by it (look.h) before the warmth. Pixels (lcd_blit, the pushes)
// are sent as they are given.
static uint8_t look_now = LOOK_DARK;
void lcd_look_set(int look) { look_now = look == LOOK_LIGHT ? LOOK_LIGHT : LOOK_DARK; }
int lcd_look(void) { return look_now; }

void lcd_fill_rect(int x, int y, int w, int h, uint16_t colour) {
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > LCD_W) w = LCD_W - x;
    if (y + h > LCD_H) h = LCD_H - y;
    if (w <= 0 || h <= 0) return;
    lcd_push_wait();
    colour = look_565(colour, look_now);   // (test 17)
    colour = tone_565(colour);
    for (int i = 0; i < w; i++) line[i] = colour;
    window(x, y, w, h);
    ram_write_begin();
    for (int r = 0; r < h; r++) spi_write16_blocking(LCD_SPI, line, (size_t)w);
    ram_write_end();
}

static bool blank_glyph(const uint8_t *g) {
    for (int i = 0; i < 7; i++)
        if (g[i]) return false;
    return true;
}

// The character's own glyph; a lower-case letter the font hasn't drawn, its capital's; anything else, '?'.
static const uint8_t *glyph(char c) {
    static const uint8_t unknown_q = '?' - 32;
    if (c < 32 || c > 126) return font5x7[unknown_q];
    const uint8_t *g = font5x7[c - 32];
    if (c == ' ' || !blank_glyph(g)) return g;
    if (c >= 'a' && c <= 'z') g = font5x7[c - 32 - 32];
    return blank_glyph(g) ? font5x7[unknown_q] : g;
}

void lcd_text(int x, int y, const char *s, int scale, uint16_t fg, uint16_t bg) {
    lcd_push_wait();
    if (scale < 1) scale = 1;
    if (scale > 8) scale = 8;
    fg = look_565(fg, look_now), bg = look_565(bg, look_now);   // (test 17)
    fg = tone_565(fg);
    bg = tone_565(bg);
    const int cw = 6 * scale, ch = 8 * scale;
    for (; *s; s++, x += cw) {
        if (x + cw > LCD_W || y + ch > LCD_H || x < 0 || y < 0) return;
        const uint8_t *g = glyph(*s);
        for (int py = 0; py < ch; py++) {
            int row = py / scale;
            uint8_t bits = row < 7 ? g[row] : 0;
            for (int px = 0; px < cw; px++) {
                int col = px / scale;
                bool on = col < 5 && (bits & (0x10 >> col));
                cell[py * cw + px] = on ? fg : bg;
            }
        }
        window(x, y, cw, ch);
        ram_write_begin();
        spi_write16_blocking(LCD_SPI, cell, (size_t)(cw * ch));
        ram_write_end();
    }
}

// (test 8) w x h pixels as they are (the caller has toned them): the uncial hand's glyphs.
void lcd_blit(int x, int y, int w, int h, const uint16_t *px) {
    lcd_push_wait();
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x + w > LCD_W || y + h > LCD_H) return;
    window(x, y, w, h);
    ram_write_begin();
    spi_write16_blocking(LCD_SPI, px, (size_t)(w * h));
    ram_write_end();
}

static uint16_t tp_sample(uint8_t command) {
    uint8_t tx[3] = {command, 0, 0}, rx[3];
    gpio_put(PIN_TP_CS, 0);
    spi_write_read_blocking(LCD_SPI, tx, rx, 3);
    gpio_put(PIN_TP_CS, 1);
    return (uint16_t)((((uint16_t)rx[1] << 8) | rx[2]) >> 3);
}

bool touch_down(void) { return !gpio_get(PIN_TP_IRQ); }

bool touch_read(uint16_t *x, uint16_t *y) {
    if (gpio_get(PIN_TP_IRQ)) return false;
    lcd_push_wait(); // the SPI idle and its receive FIFO empty, or the touch reads stale words
    spi_set_format(LCD_SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    spi_set_baudrate(LCD_SPI, TP_HZ);
    uint32_t sx = 0, sy = 0;
    for (int i = 0; i < 4; i++) {
        sx += tp_sample(0xD0); // X, 12-bit, differential, power down between conversions
        sy += tp_sample(0x90); // Y
    }
    spi_set_baudrate(LCD_SPI, lcd_baud);
    spi_set_format(LCD_SPI, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    *x = (uint16_t)(sx / 4);
    *y = (uint16_t)(sy / 4);
    return !gpio_get(PIN_TP_IRQ); // still pressed, so the readings are good
}

// Stephen's corners and centre (test 1, 2026-11-09). The touch chip's axes are swapped against the screen's:
// its X runs down the screen, its Y right to left.
bool touch_screen(int *x, int *y) {
    uint16_t rx, ry;
    if (!touch_read(&rx, &ry)) return false;
    int sx = ((3890 - (int)ry) * LCD_W) / 3600;
    int sy = (((int)rx - 318) * LCD_H) / 3482;
    *x = sx < 0 ? 0 : sx >= LCD_W ? LCD_W - 1 : sx;
    *y = sy < 0 ? 0 : sy >= LCD_H ? LCD_H - 1 : sy;
#if VIZ_FLIP
    // (test 15) The picture is half a turn round, so the same spot on the glass is the opposite pixel.
    *x = LCD_W - 1 - *x;
    *y = LCD_H - 1 - *y;
#endif
    return true;
}

uint32_t lcd_set_hz(uint32_t hz) {
    lcd_push_wait();
    lcd_baud = spi_set_baudrate(LCD_SPI, hz);
    return lcd_baud;
}

uint32_t lcd_hz(void) { return lcd_baud; }

// After trying a speed the screen couldn't take: its settings again, at whatever speed is set now.
void lcd_resetup(void) {
    lcd_push_wait();
    const uint8_t pix = 0x55, mad = VIZ_MADCTL;
    cmd(0x11, NULL, 0);
    cmd(0x3A, &pix, 1);
    cmd(0x36, &mad, 1);
    send_panel(&panel_now);
    cmd(0x20, NULL, 0);
    cmd(0x13, NULL, 0);
    cmd(0x29, NULL, 0);
}

void HOT(lcd_push_begin)(int x, int y, int w, int h, const uint16_t *px) {
    lcd_push_wait();
    static bool claimed;
    if (!claimed) { dma_channel_claim(LCD_DMA_CH); claimed = true; }
    window(x, y, w, h);
    ram_write_begin();
    dma_channel_config c = dma_channel_get_default_config(LCD_DMA_CH);
    channel_config_set_transfer_data_size(&c, DMA_SIZE_16);
    channel_config_set_dreq(&c, spi_get_dreq(LCD_SPI, true));
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);
    dma_channel_configure(LCD_DMA_CH, &c, &spi_get_hw(LCD_SPI)->dr, px, (uint32_t)(w * h), true);
    pushing = true;
}

bool HOT(lcd_push_busy)(void) {
    return pushing && dma_channel_is_busy(LCD_DMA_CH);
}

// The DMA is done when the last word is in the FIFO, not when it has gone out: wait for the SPI to finish
// shifting before the screen is deselected, then empty the receive FIFO the push filled and clear its overrun.
void HOT(lcd_push_wait)(void) {
    if (!pushing) return;
    dma_channel_wait_for_finish_blocking(LCD_DMA_CH);
    while (spi_get_hw(LCD_SPI)->sr & SPI_SSPSR_BSY_BITS) tight_loop_contents();
    while (spi_is_readable(LCD_SPI)) (void)spi_get_hw(LCD_SPI)->dr;
    spi_get_hw(LCD_SPI)->icr = SPI_SSPICR_RORIC_BITS;
    ram_write_end();
    pushing = false;
}
