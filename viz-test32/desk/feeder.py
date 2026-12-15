#!/usr/bin/env python3
"""Feeds the VOXBOX's desk page from the Mac it is plugged into: the time, the weather, and whatever else you have.

    python3 feeder.py [config.json]        (default: ~/.config/voxbox-desk/config.json)

The box has no network and no clock. This finds it on USB by its name ("AISLING viz ..."), opens its serial port
and sends lines the desk page understands (desk.h): the time once a minute, the weather every quarter of an hour
(Open-Meteo, no account), and the lines printed by your own command, if the config names one (`extra_cmd`: any
program that prints lines starting '!', such as `!P 5214|38`), every `extra_every` seconds. When that program
prints several lines of one kind (three `!N` lines, say), the page shows them in turn, a minute each.
The page's names for the place, its two counts and its row of lights come from the config's `labels`
(`{"place": "Southend", "count1": "Plays", "count2": "Stars", "services": "Home"}`), nine letters each at most.

It never sets the port to 1200 baud (that restarts the box into its loader). To load a new build, stop this first,
or just load: when the box goes away the port is closed and looked for again.

Python 3 standard library only.
"""
import datetime, json, os, re, subprocess, sys, termios, time, urllib.request

CONFIG = os.path.expanduser(sys.argv[1] if len(sys.argv) > 1 else "~/.config/voxbox-desk/config.json")
DEFAULTS = {"name": "AISLING viz", "latitude": 51.5, "longitude": 0.0, "extra_cmd": "", "extra_every": 300,
            "weather_every": 900, "labels": {}}
LABELS = {"place": 0, "count1": 1, "count2": 2, "services": 3}   # config "labels": {"place": "Southend", ...}

# WMO weather codes as Open-Meteo gives them: the long words and a short one for the narrow look.
WMO = {0: ("clear", "clear"), 1: ("mostly clear", "clear"), 2: ("part cloudy", "cloud"), 3: ("cloudy", "cloud"),
       45: ("fog", "fog"), 48: ("freezing fog", "fog"), 51: ("light drizzle", "drizzle"), 53: ("drizzle", "drizzle"),
       55: ("heavy drizzle", "drizzle"), 56: ("icy drizzle", "drizzle"), 57: ("icy drizzle", "drizzle"),
       61: ("light rain", "rain"), 63: ("rain", "rain"), 65: ("heavy rain", "rain"), 66: ("icy rain", "rain"),
       67: ("icy rain", "rain"), 71: ("light snow", "snow"), 73: ("snow", "snow"), 75: ("heavy snow", "snow"),
       77: ("snow grains", "snow"), 80: ("showers", "showers"), 81: ("showers", "showers"),
       82: ("heavy showers", "showers"), 85: ("snow showers", "snow"), 86: ("snow showers", "snow"),
       95: ("thunder", "thunder"), 96: ("thunder, hail", "thunder"), 99: ("thunder, hail", "thunder")}
WET = 0.15   # mm in an hour that counts as rain


def log(*a):
    print(datetime.datetime.now().strftime("%H:%M:%S"), *a, flush=True)


def config():
    c = dict(DEFAULTS)
    try:
        with open(CONFIG) as f:
            c.update(json.load(f))
    except FileNotFoundError:
        pass
    return c


def find_port(name):
    """The callout device of the USB device whose product name starts with `name`, or None."""
    out = subprocess.run(["ioreg", "-r", "-c", "IOUSBHostDevice", "-l", "-w0"], capture_output=True, text=True).stdout
    for block in re.split(r"\n(?=\+-o )", out):
        if re.search(r'"USB Product Name" = "%s' % re.escape(name), block):
            m = re.search(r'"IOCalloutDevice" = "([^"]+)"', block)
            if m:
                return m.group(1)
    return None


def open_port(path):
    fd = os.open(path, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    a = termios.tcgetattr(fd)
    a[0] = a[1] = a[3] = 0
    a[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
    a[4] = a[5] = termios.B115200   # never 1200: that is the box's way into its loader
    termios.tcsetattr(fd, termios.TCSANOW, a)
    return fd


def weather(c):
    url = ("https://api.open-meteo.com/v1/forecast?latitude=%s&longitude=%s&current=temperature_2m,weather_code,"
           "precipitation&hourly=precipitation&forecast_hours=13&timezone=auto" % (c["latitude"], c["longitude"]))
    with urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": "voxbox-desk"}), timeout=15) as r:
        j = json.load(r)
    cur = j["current"]
    long, short = WMO.get(int(cur["weather_code"]), ("", ""))
    hours = list(zip(j["hourly"]["time"], j["hourly"]["precipitation"]))[1:]   # the hours to come
    wet_now = cur.get("precipitation", 0) >= WET or int(cur["weather_code"]) >= 51
    line = "Rain for hours" if wet_now else "Dry for hours"
    for t, mm in hours:
        if (mm < WET) == wet_now:
            line = ("Dry by %s" if wet_now else "Rain by %s") % t[11:16]
            break
    return "!W %d|%s|%s|%s" % (round(cur["temperature_2m"]), long, short, line)


def extra(c):
    out = subprocess.run(c["extra_cmd"], shell=True, capture_output=True, text=True, timeout=60).stdout
    return [l.strip() for l in out.splitlines() if l.startswith("!")]


def main():
    fd, port = None, None
    held = {}                  # the last good line of each kind, sent again whenever the box comes back
    turns = {}                 # kinds the command gave several lines of: shown in turn, a minute each
    turn = 0
    due = {"time": 0, "weather": 0, "extra": 0}
    log("feeder started; config", CONFIG)
    while True:
        c = config()
        now = time.time()
        if fd is None:
            port = find_port(c["name"])
            if not port:
                time.sleep(5)
                continue
            try:
                fd = open_port(port)
            except OSError as e:
                log("couldn't open", port, e)
                time.sleep(5)
                continue
            log("the box is on", port)
            time.sleep(1.5)    # it sends a page of log when the port opens
            due["time"] = 0
            fresh = list(held.values())
        else:
            fresh = []
        try:
            for k, v in c["labels"].items():   # the names, whenever the config's change
                if k in LABELS and held.get("L%d" % LABELS[k]) != "!L %d|%s" % (LABELS[k], v):
                    held["L%d" % LABELS[k]] = "!L %d|%s" % (LABELS[k], v)
                    fresh.append(held["L%d" % LABELS[k]])
            if now >= due["weather"]:
                due["weather"] = now + c["weather_every"]
                try:
                    held["W"] = weather(c)
                    fresh.append(held["W"])
                except Exception as e:
                    log("weather:", e)
                    due["weather"] = now + 120
            if c["extra_cmd"] and now >= due["extra"]:
                due["extra"] = now + c["extra_every"]
                try:
                    kinds = {}
                    for l in extra(c):
                        kinds.setdefault(l[1:4] if l[1] == "L" else l[1], []).append(l)
                    for k, ls in kinds.items():
                        if len(ls) > 1:
                            turns[k] = ls
                            ls = [ls[turn % len(ls)]]
                        else:
                            turns.pop(k, None)
                        if held.get(k) != ls[0] or k not in turns:
                            held[k] = ls[0]
                            fresh.append(ls[0])
                except Exception as e:
                    log("extra_cmd:", e)
            if now >= due["time"]:
                due["time"] = now + 60 - (now % 60) + 0.5   # just after each minute turns
                turn += 1
                for k, ls in turns.items():
                    if held.get(k) != ls[turn % len(ls)]:
                        held[k] = ls[turn % len(ls)]
                        fresh.append(held[k])
                fresh.insert(0, "!T " + datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"))
            for l in fresh:
                os.write(fd, (l + "\n").encode())
                if not l.startswith("!T"):
                    log("sent", l)
                time.sleep(0.05)
            while True:        # what the box says is read and dropped, so it never waits on us
                try:
                    if not os.read(fd, 4096):
                        raise OSError("the port closed")
                except BlockingIOError:
                    break
        except OSError as e:
            log("the box went away:", e)
            try:
                os.close(fd)
            except OSError:
                pass
            fd = None
            time.sleep(3)
            continue
        time.sleep(1)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
