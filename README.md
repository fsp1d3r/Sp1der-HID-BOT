# ESP32-S3 fsp1d3r HID — Fsp1d3r-LAB (fsp1d3r)

Lean, offline firmware for **authorized** HID testing on your own hardware/lab.

- USB HID payload execution (DuckyScript), quick type, live keyboard, Unicode/emoji, key combos, mouse
- SH1106 128x64 OLED: one-time **MADE BY SPIDER** boot splash, 10 animation sets, web-sent text messages, web pixel drawing canvas, blank screen, 3-tap touch menu
- Single clearly named WiFi AP + captive-portal web UI at `http://192.168.4.1`
- GPIO7 TTP223 digital touch control — 1 tap switches animation, 3 taps opens the menu
- **`fsp1d3r` watermark** in the web UI, boot splash, startup text and docs (not on animation frames)
- Instagram: **[@fsp1d3r](https://www.instagram.com/fsp1d3r/)** (`fsp1d3r`)

**fsp1d3r HID.** There is no WiFi attack engine, no BLE code, no deauth, no scanning,
no advertising flood, no evil twin, no credential capture, no PIN brute force,
no QR/XO/clock and no BLE HID. The WiFi radio exists only to host the control page.

> AUTHORIZED USE ONLY: use on your own hardware/lab or with explicit written permission.

## Access

- AP SSID: `Fsp1d3r-LAB`
- AP password: `h1dattack`
- Control page: `http://192.168.4.1`

The AP is a captive portal: DNS and HTTP redirect send any client request to the
local control UI. Change the name with `AP_SSID` in `esp32-hid-only.ino`. Set
`PORTAL_REDIRECT_URL` to an external URL if you want clients redirected elsewhere;
leave it empty for the local page.

## Wiring

| OLED (SH1106 I2C) | ESP32-S3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

I2C addresses `0x3C` then `0x3D` are probed.

| TTP223 module | ESP32-S3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| OUT | GPIO 7 |

GPIO7 is a digital input with an internal pull-down; active-low modules are
detected automatically at boot. Gestures are grouped into quick bursts (max
~450 ms between taps) — pause ~0.5 s between gestures.

| Gesture | Normal mode | Menu mode |
|---|---|---|
| **1 tap** | next OLED animation (also skips the boot splash) | move cursor down |
| **2 taps** | run selected HID preset | open / activate item |
| **3 taps** | open OLED menu | go back one level (exit at root) |
| **Long press** (~800 ms) | stop queue, release keys | exit menu + stop queue |

At power-up the OLED plays a short **MADE BY SPIDER** splash once (~2.7 s) and
then starts the 10 animation sets. The splash never appears in the animation
rotation; any tap or a web display command skips it immediately. HID presets
are chosen from the 3-tap menu (`HID ATTACKS`), then run with 2 taps.

### OLED menu

3 taps opens `MAIN MENU`:

- **HID ATTACKS** — 9 built-in presets
- **ANIMATIONS** — `< PREV` / `NEXT >` / `BACK`
- **STATUS** — SSID, IP, queue, uptime, heap, clients
- **SETTINGS** — `RESTART`, `ANIMATIONS`, `STATUS`, `BACK`

Presets: `notepad`, `run`, `cmd`, `demo`, `mac_term`, `hello`, `repeat`,
`m_square`, `hold`. The `mac_term` preset opens Terminal, runs `ls -R` 20 times,
then Firefox with the permanent URL.

### OLED message from web

Open `oled_message` in the sidebar, type up to 160 ASCII characters, pick a
layout and a display time (5 s / 10 s / 30 s / until cleared), then press
**SEND TO OLED**. Non-ASCII bytes become `?`. The web page shows a live ASCII
preview of the selected layout. The bottom two rows hold a draining timer bar
(solid when the message is persistent). When the timer expires — or you press
**CLEAR** — the board returns to the animation loop. A single touch also skips
straight to the next animation.

Four layouts:

| Style | Look | Capacity |
|---|---|---|
| `card` | inverted `fsp1d3r MSG` header, framed body, footer | 5 lines × 20 chars |
| `terminal` | `> fsp1d3r@hid` prompt, dashed rule, blinking caret | 5 lines × 20 chars |
| `big` | large double-size type, centred | 3 lines × 10 chars |
| `banner` | inverted text blocks, centred | 4 lines × 16 chars |

- API: `POST /api/message?ms=10000&style=card` with the message as the raw
  request body (`ms=0` keeps it on screen until cleared; `style` is `card`,
  `terminal`, `big` or `banner`); `POST /api/message?mode=clear` restores
  animations.

### OLED pixel drawing

Open `oled_draw` for a true 128×64 monochrome canvas. Drag/swipe with the pen
or eraser, then press **SEND TO OLED** — the bitmap is sent as 1024 bytes
(base64 encoded, 16 bytes per row, MSB = leftmost pixel) and drawn at 0,0.
**CLEAR CANVAS** and **INVERT** edit locally; **RESUME ANIMATIONS** takes the
panel back to the animation loop. A single touch also skips the drawing.

- API: `POST /api/draw` with the base64 bitmap as the raw body;
  `POST /api/draw?mode=clear` restores animations.

## HID command set

| Command | Effect |
|---|---|
| `REM ...` / `// ...` | comment |
| `DELAY <ms>` | wait (clamped, and the OLED keeps animating) |
| `DEFAULTDELAY <ms>` / `DEFAULT_DELAY <ms>` | delay between queued lines |
| `DEFAULTSTRINGDELAY <ms>` / `STRINGDELAY <ms>` | delay between characters |
| `STRING <text>` / `STRINGLN <text>` | type text / type + Enter |
| `REPEAT <n>` | repeat the previous command n times |
| `REPEAT <n> <command>` | **inline repeat**, e.g. `REPEAT 3 STRINGLN fsp1d3r` |
| `HOLD <keys>` | press and hold keys across following lines |
| `RELEASE` / `RELEASE <keys>` | release held keys (all, or just the listed ones) |
| `UNICODE [WIN\|MAC\|LINUX] <text>` | clipboard fallback for glyphs HID cannot emit |
| `MOUSE <dx> <dy> [scroll]` / `CLICK left\|right\|middle` | pointer control |

Key tokens: `ENTER ESC TAB SPACE BACKSPACE DELETE INSERT HOME END UP DOWN LEFT
RIGHT PAGEUP PAGEDOWN CAPSLOCK F1..F12 PRINTSCREEN SCROLLLOCK PAUSE NUMLOCK`,
modifiers `CTRL ALT SHIFT GUI`, and single characters.

Non-ASCII characters typed with `STRING` are skipped per UTF-8 code point so an
emoji cannot derail the rest of the script; use `UNICODE` to emit them.

## Animation during HID execution

Animations no longer freeze behind payload delays:

- the 250 ms throttle applied while `queueRunning` was removed;
- `animTick()` is pumped throughout `DELAY`, long `STRING` typing, Unicode
  clipboard setup and chunked mouse moves;
- starting a payload restores `DM_ANIM`, so a script queued from the menu or web
  UI resumes the OLED animation immediately;
- the web UI shows the **current line** and a **queue progress** bar via
  `/api/status` (`current`, `done`, `total`).

The lowercase `fsp1d3r` watermark appears on the one-time OLED boot splash and
as a translucent overlay in the web UI; animation frames are drawn without it.
The OLED boot splash and web UI also show the Instagram ID
[@fsp1d3r](https://www.instagram.com/fsp1d3r/), linked from the sidebar, header
and overlay.

## Board settings (Arduino IDE)

- Board: **ESP32S3 Dev Module**
- USB Mode: **USB-OTG (TinyUSB)**
- USB CDC On Boot: **Disabled** (the board enumerates as HID keyboard/mouse)
- Partition Scheme: **Huge APP (3 MB No OTA / 1 MB SPIFFS)**

## Build / upload

```bash
cd /Users/spider/Documents/esp32-s3-jammer/esp32-hid-only
pio run
pio run -t upload
```

`board_upload.after_reset = watchdog_reset` restarts the sketch after flashing;
`ARDUINO_USB_MODE=0` selects USB-OTG/TinyUSB on arduino-esp32 3.x. The Arduino
core in this environment is patched with `esptool --after watchdog-reset`, so the
sketch also auto-starts from the IDE.

## Files

- `esp32-hid-only.ino` — AP, web routes, HID executor, queue, USB setup, touch, menu
- `web_ui.h` — embedded offline control page (fsp1d3r watermark)
- `display_ui.h` — OLED layer, boot splash, animations, watermark, 3-tap menu
- `animations.h` + `*_frame_*.h` — the 10 animation sets
- `text_util.h` — UTF-8/ASCII helpers
- `platformio.ini` — PlatformIO build config
