# Notices

A built `.uf2` of this project contains code from the projects below, each under its own licence. Their copyright
notices and licence texts follow, as those licences ask. This project's own code is under the GPL-3.0 (`LICENSE`).

## Raspberry Pi Pico SDK 2.3.1

https://github.com/raspberrypi/pico-sdk

    Copyright 2020 (c) 2020 Raspberry Pi (Trading) Ltd.

    Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
    following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following
       disclaimer.

    2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following
       disclaimer in the documentation and/or other materials provided with the distribution.

    3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote products
       derived from this software without specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
    INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
    DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
    SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
    WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
    THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

## TinyUSB 0.18.0

https://github.com/hathach/tinyusb

    The MIT License (MIT)

    Copyright (c) 2018, hathach (tinyusb.org)

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in
    all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
    THE SOFTWARE.

## Pico-PIO-USB 0.7.3

https://github.com/sekigon-gonnoc/Pico-PIO-USB

    MIT License

    Copyright (c) 2021 sekigon-gonnoc

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.

## FatFs R0.15 with patch 1 (from test 12)

http://elm-chan.org/fsw/ff/

    FatFs - Generic FAT Filesystem Module  R0.15 w/patch1

    Copyright (C) 2022, ChaN, all right reserved.

    FatFs module is an open source software. Redistribution and use of FatFs in
    source and binary forms, with or without modification, are permitted provided
    that the following condition is met:

    1. Redistributions of source code must retain the above copyright notice,
       this condition and the following disclaimer.

    This software is provided by the copyright holder and contributors "AS IS"
    and any warranties related to this software are DISCLAIMED.
    The copyright owner or contributors be NOT LIABLE for any damages caused
    by use of this software.

## fm1-aisling's tools/fm1_install.py (from test 19)

https://github.com/stephencummins/fm1-aisling

`swap.c` and `swap.h` are a port to C of that file: the update's messages, its two steps and its waits.

    Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments

    This program is free software: you can redistribute it and/or modify it under the terms of the GNU General
    Public License as published by the Free Software Foundation, version 3.

    This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
    implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
    (`LICENSE`) for more details.

## The desk page's typefaces (from test 31)

Typefaces under the SIL Open Font License 1.1, from https://github.com/google/fonts. The font files and
each one's licence are in `viz-test32/desk/fonts/` (build 31's three in `viz-test31/desk/fonts/`); `desk/make_assets.py` draws their glyphs into `desk_art.c`,
which is built into the box's program.

- Fredoka (the gnomes look of build 31; the sixties look's small hand): Copyright 2016 The Fredoka Project Authors (https://github.com/hafontia/Fredoka-One)
- Cormorant Garamond (the le Brocquy look): Copyright 2015 the Cormorant Project Authors (github.com/CatharsisFonts/Cormorant)
- Jersey 10 (the lo-fi look): Copyright 2023 The Soft Type Project Authors (https://github.com/scfried/soft-type-jersey)
- Bangers (the manga look): Copyright 2010 The Bangers Project Authors (https://github.com/googlefonts/bangers)
- Comic Neue (the manga look): Copyright 2014 The Comic Neue Project Authors (https://github.com/crozynski/comicneue)
- Orbitron (the eighties look): Copyright 2018 The Orbitron Project Authors (https://github.com/theleagueof/orbitron)
- Rajdhani (the eighties and elite looks): Copyright (c) 2014, Indian Type Foundry (info@indiantypefoundry.com)
- Bagel Fat One (the sixties look): Copyright 2022 The Bagel Fat Project Authors (https://github.com/JAMO-TYPEFACE/BagelFat)

## The C library and compiler support

Built with the Arm GNU Toolchain 14.3.rel1. The binary links newlib (BSD-style licences, listed in the toolchain's
`share/doc`) and libgcc (GPL-3.0 with the GCC Runtime Library Exception).
