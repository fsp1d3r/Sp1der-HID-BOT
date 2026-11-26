/*
 * ============================================================================
 *  ESP32-S3  fsp1d3r HID  +  SH1106 OLED ANIMATIONS
 * ============================================================================
 *
 *  - Native USB enumerates as keyboard + mouse (composite HID).
 *  - WiFi AP + hacker-style web UI: DuckyScript, quick type, live keyboard,
 *    Unicode/emoji, keys and mouse.
 *  - SH1106 128x64 OLED: one-shot MADE BY SPIDER boot splash, 10 animation sets,
 *    web-sent text messages and a web pixel-drawing canvas.
 *  - NOTHING ELSE: no WiFi/BLE attacks, no BLE HID, no QR/XO/clock.
 *  - Watermark: fsp1d3r (web UI, boot splash, docs — not on animation frames).
 *  - Instagram: https://www.instagram.com/fsp1d3r/
 *
 *  AUTHORIZED USE ONLY — own hardware / written permission.
 *
 *  Arduino IDE (ESP32S3 Dev Module):
 *    USB Mode .......... USB-OTG (TinyUSB)
 *    USB CDC On Boot ... Disabled
 *    Partition Scheme .. Huge APP (3MB No OTA/1MB SPIFFS)
 *
 *  AP: SSID "Fsp1d3r-LAB" / pass "h1dattack"  ->  http://192.168.4.1
 * ============================================================================
 */

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

#include "USB.h"
#include "USBHIDKeyboard.h"
#include "USBHIDMouse.h"

#include "text_util.h"
#include "web_ui.h"

// ---------------------------------------------------------------------------
//  Configuration
// ---------------------------------------------------------------------------
#define AP_SSID       "Fsp1d3r"
#define AP_PASS       "h1dattack"
#define AP_CHANNEL    1

// Captive portal target. Leave empty to force clients to the local control UI.
// Set this to e.g. "https://example.com" to redirect to an external page.
#define PORTAL_REDIRECT_URL ""
#define DNS_PORT          53

#define STATUS_LED    2
#define TOUCH_PIN     7          // GPIO7 - TTP223 touch module digital OUT

#define DEF_STRING_DELAY   8
#define DEF_LINE_DELAY     0
#define JOB_MAX            300
#define JOB_BYTES_MAX      32768
#define MAX_BODY           8192

#include "display_ui.h"

void displayTick();   // defined in this sketch; used by HID delay pumps


// ---------------------------------------------------------------------------
//  Globals
// ---------------------------------------------------------------------------
USBHIDKeyboard Keyboard;
USBHIDMouse    Mouse;
WebServer      server(80);
DNSServer      dnsServer;

// --- payload job queue (ring buffer of lines) ---
String  jobQueue[JOB_MAX];
int     jobHead  = 0;
int     jobTail  = 0;
int     jobCount = 0;
unsigned long jobBytes = 0;   // total length of queued lines

unsigned long stringDelay = DEF_STRING_DELAY;
unsigned long lineDelay   = DEF_LINE_DELAY;
unsigned long nextJobAt    = 0;

bool          queueRunning = false;
unsigned long payloadsRun  = 0;
unsigned long keysSent     = 0;
unsigned long charsTyped   = 0;
unsigned long unicodeSkipped = 0;   // emoji / non-ASCII chars USB HID could not send
uint8_t       unicodeOS    = 0;     // 0=Windows, 1=macOS, 2=Linux (clipboard fallback)
String        lastLine     = "";
String        currentLine  = "";          // line executing right now (web UI status)
int           runDoneLines = 0;
int           runTotalLines = 0;
static uint8_t heldCodes[12];             // keys held by HOLD across lines
static int     heldCount = 0;

unsigned long lastDisp = 0;   // display refresh timer

// Survives ESP.restart(). On the first boot after flashing, the WiFi driver can
// still be initialising when softAP() is called; if it fails we reboot a couple
// of times instead of leaving the AP dead until somebody presses the button.
RTC_DATA_ATTR static uint8_t apBootRetries = 0;

// --- touch attack control (GPIO7 / TTP223 digital OUT) ---
// 1 tap: next OLED animation (or move menu cursor) — skips boot splash too
// 2 taps: run selected HID preset (or select menu item)
// 3 taps: open the OLED menu (or go back / exit it)
// Long press: stop queue, release keys, exit menu
struct TouchPreset { const char *name; const char *script; };
static const TouchPreset TOUCH_PRESETS[] = {
  {"notepad",  "DELAY 800\nGUI r\nDELAY 500\nSTRING notepad\nENTER\nDELAY 1000\nSTRINGLN fsp1d3r / fsp1d3r HID"},
  {"run",      "DELAY 500\nGUI r\nDELAY 500"},
  {"cmd",      "DELAY 500\nGUI r\nDELAY 500\nSTRING cmd\nENTER\nDELAY 1000"},
  {"demo",     "DELAY 300\nSTRING fsp1d3r / fsp1d3r HID online\nENTER"},
  {"mac_term", "DELAY 1500\n\nGUI SPACE\nDELAY 100\nSTRING Terminal\nDELAY 2000\nENTER\nDELAY 2000\n\n"
               "STRING ls -R\nENTER\nDELAY 100\n\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n"
               "GUI N\nDELAY 150\nSTRING ls -R\nENTER\nDELAY 100\n\n"
               "GUI SPACE\nDELAY 1000\nSTRING firefox\nDELAY 2000\nENTER\nDELAY 2000\nCTRL L\n"
               "STRING https://www.youtube.com/watch?v=oQinYOUfDMI&list=RDoQinYOUfDMI&start_radio=1\n"
               "ENTER\nDELAY 3000\nGUI SPACE\n"},
  {"hello",    "DELAY 200\nSTRING fsp1d3r / fsp1d3r HID\nENTER"},
  {"repeat",   "DELAY 200\nREPEAT 3 STRINGLN fsp1d3r line\nDELAY 100"},
  {"m_square", "DELAY 200\nMOUSE 40 0\nMOUSE 0 40\nMOUSE -40 0\nMOUSE 0 -40\nCLICK left"},
  {"hold",     "DELAY 300\nHOLD GUI\nDELAY 100\nSTRING r\nDELAY 300\nRELEASE\nDELAY 300\nSTRING cmd\nENTER"},
};
static const int TOUCH_PRESET_COUNT = sizeof(TOUCH_PRESETS) / sizeof(TOUCH_PRESETS[0]);
static int  touchSel = 0;
static bool touchDown = false;
static bool touchLongFired = false;
static unsigned long touchDownAt = 0;
static unsigned long touchLastChange = 0;
static int  tapBurst = 0;             // taps in the current quick sequence
static unsigned long tapLastAt = 0;
static const unsigned long TAP_WINDOW_MS = 450;  // settle time before dispatch
static bool touchActiveHigh = true;  // TTP223 default: OUT goes HIGH when touched
static const unsigned long TOUCH_DEBOUNCE_MS = 40;
static const unsigned long TOUCH_LONG_MS = 800;

// ---------------------------------------------------------------------------
//  Key name -> key-code table
// ---------------------------------------------------------------------------
#ifndef KEY_LEFT_CTRL
#define KEY_LEFT_CTRL    0x80
#endif
#ifndef KEY_LEFT_SHIFT
#define KEY_LEFT_SHIFT   0x81
#endif
#ifndef KEY_LEFT_ALT
#define KEY_LEFT_ALT     0x82
#endif
#ifndef KEY_LEFT_GUI
#define KEY_LEFT_GUI     0x83
#endif
#ifndef KEY_RIGHT_CTRL
#define KEY_RIGHT_CTRL   0x84
#endif
#ifndef KEY_RIGHT_SHIFT
#define KEY_RIGHT_SHIFT  0x85
#endif
#ifndef KEY_RIGHT_ALT
#define KEY_RIGHT_ALT    0x86
#endif
#ifndef KEY_RIGHT_GUI
#define KEY_RIGHT_GUI    0x87
#endif
#ifndef KEY_UP_ARROW
#define KEY_UP_ARROW     0xDA
#endif
#ifndef KEY_DOWN_ARROW
#define KEY_DOWN_ARROW   0xD9
#endif
#ifndef KEY_LEFT_ARROW
#define KEY_LEFT_ARROW   0xD8
#endif
#ifndef KEY_RIGHT_ARROW
#define KEY_RIGHT_ARROW  0xD7
#endif
#ifndef KEY_BACKSPACE
#define KEY_BACKSPACE    0xB2
#endif
#ifndef KEY_TAB
#define KEY_TAB          0xB3
#endif
#ifndef KEY_RETURN
#define KEY_RETURN       0xB0
#endif
#ifndef KEY_ESC
#define KEY_ESC          0xB1
#endif
#ifndef KEY_INSERT
#define KEY_INSERT       0xD1
#endif
#ifndef KEY_DELETE
#define KEY_DELETE       0xD4
#endif
#ifndef KEY_PAGE_UP
#define KEY_PAGE_UP      0xD3
#endif
#ifndef KEY_PAGE_DOWN
#define KEY_PAGE_DOWN    0xD6
#endif
#ifndef KEY_HOME
#define KEY_HOME         0xD2
#endif
#ifndef KEY_END
#define KEY_END          0xD5
#endif
#ifndef KEY_CAPS_LOCK
#define KEY_CAPS_LOCK    0xC1
#endif
#ifndef KEY_PRINT_SCREEN
#define KEY_PRINT_SCREEN 0xCE
#endif
#ifndef KEY_SCROLL_LOCK
#define KEY_SCROLL_LOCK  0xCF
#endif
#ifndef KEY_PAUSE
#define KEY_PAUSE        0xD0
#endif
#ifndef KEY_NUM_LOCK
#define KEY_NUM_LOCK     0xDB
#endif
#ifndef KEY_F1
#define KEY_F1           0xC2
#endif
#ifndef KEY_F2
#define KEY_F2           0xC3
#endif
#ifndef KEY_F3
#define KEY_F3           0xC4
#endif
#ifndef KEY_F4
#define KEY_F4           0xC5
#endif
#ifndef KEY_F5
#define KEY_F5           0xC6
#endif
#ifndef KEY_F6
#define KEY_F6           0xC7
#endif
#ifndef KEY_F7
#define KEY_F7           0xC8
#endif
#ifndef KEY_F8
#define KEY_F8           0xC9
#endif
#ifndef KEY_F9
#define KEY_F9           0xCA
#endif
#ifndef KEY_F10
#define KEY_F10          0xCB
#endif
#ifndef KEY_F11
#define KEY_F11          0xCC
#endif
#ifndef KEY_F12
#define KEY_F12          0xCD
#endif

struct KeyMap { const char *name; uint8_t code; };

const KeyMap KEYS[] = {
  {"CTRL", KEY_LEFT_CTRL}, {"CONTROL", KEY_LEFT_CTRL},
  {"SHIFT", KEY_LEFT_SHIFT},
  {"ALT", KEY_LEFT_ALT},
  {"GUI", KEY_LEFT_GUI}, {"WINDOWS", KEY_LEFT_GUI}, {"WIN", KEY_LEFT_GUI},
  {"SUPER", KEY_LEFT_GUI}, {"COMMAND", KEY_LEFT_GUI}, {"CMD", KEY_LEFT_GUI},
  {"META", KEY_LEFT_GUI},
  {"RCTRL", KEY_RIGHT_CTRL}, {"RSHIFT", KEY_RIGHT_SHIFT},
  {"RALT", KEY_RIGHT_ALT}, {"RGUI", KEY_RIGHT_GUI},
  {"ENTER", KEY_RETURN}, {"RETURN", KEY_RETURN},
  {"ESC", KEY_ESC}, {"ESCAPE", KEY_ESC},
  {"BACKSPACE", KEY_BACKSPACE}, {"BKSP", KEY_BACKSPACE},
  {"TAB", KEY_TAB},
  {"SPACE", ' '},
  {"CAPSLOCK", KEY_CAPS_LOCK},
  {"DELETE", KEY_DELETE}, {"DEL", KEY_DELETE},
  {"INSERT", KEY_INSERT}, {"INS", KEY_INSERT},
  {"HOME", KEY_HOME}, {"END", KEY_END},
  {"PAGEUP", KEY_PAGE_UP}, {"PAGEDOWN", KEY_PAGE_DOWN},
  {"UP", KEY_UP_ARROW}, {"DOWN", KEY_DOWN_ARROW},
  {"LEFT", KEY_LEFT_ARROW}, {"RIGHT", KEY_RIGHT_ARROW},
  {"UPARROW", KEY_UP_ARROW}, {"DOWNARROW", KEY_DOWN_ARROW},
  {"LEFTARROW", KEY_LEFT_ARROW}, {"RIGHTARROW", KEY_RIGHT_ARROW},
  {"PRINTSCREEN", KEY_PRINT_SCREEN}, {"PRTSC", KEY_PRINT_SCREEN},
  {"SCROLLLOCK", KEY_SCROLL_LOCK}, {"PAUSE", KEY_PAUSE},
  {"NUMLOCK", KEY_NUM_LOCK},
  {"F1", KEY_F1}, {"F2", KEY_F2}, {"F3", KEY_F3}, {"F4", KEY_F4},
  {"F5", KEY_F5}, {"F6", KEY_F6}, {"F7", KEY_F7}, {"F8", KEY_F8},
  {"F9", KEY_F9}, {"F10", KEY_F10}, {"F11", KEY_F11}, {"F12", KEY_F12},
};

int resolveKey(const String &tok) {
  if (tok.length() == 1) {
    uint8_t c = (uint8_t)tok[0];
    // A single byte >= 0x80 (latin-1 text, or half a UTF-8 sequence split on a
    // space) must never reach Keyboard.press(): the core maps 0x80-0x87 to
    // modifier bits and 0x88+ to "usage - 0x88", which fires random keys and
    // can leave Ctrl/Shift/Alt stuck down.
    if (c < 0x20 || c > 0x7E) return -1;
    return c;
  }
  String u = asciiUpper(tok);
  for (unsigned i = 0; i < sizeof(KEYS) / sizeof(KEYS[0]); i++) {
    if (u == KEYS[i].name) return KEYS[i].code;
  }
  return -1;
}

// ---------------------------------------------------------------------------
//  Low-level HID helpers
// ---------------------------------------------------------------------------
void tapKey(uint8_t code) {
  Keyboard.press(code);
  delay(3);
  Keyboard.release(code);
  keysSent++;
}

// Time pump used by the Unicode clipboard fallback: keep the OLED and the
// web server alive through every blocking setup delay.
static void hidPump(unsigned long ms) {
  unsigned long end = millis() + ms;
  while ((long)(millis() - end) < 0) {
    server.handleClient();
    displayTick();
    delay(1);
  }
}

void typeString(const String &s) {
  unsigned i = 0;
  while (i < s.length()) {
    uint8_t c = (uint8_t)s[i];
    if (c < 0x80) {
      if (c >= 32 && c <= 126) {
        Keyboard.write(c);
        charsTyped++;
        if (stringDelay) delay(stringDelay);
      }
      i++;
    } else {
      // Non-ASCII (emoji, accents, CJK...). A USB HID keyboard cannot emit
      // these, so consume the whole UTF-8 code point and keep going instead of
      // letting the byte stream derail the payload.
      i += utf8SeqLen(c);
      unicodeSkipped++;
    }
    displayTick();   // animations keep running while a long string is typed
    yield();   // let the web server + USB stack breathe during long strings
  }
}

// Send a key combo like "GUI r" / "CTRL ALT DELETE". Returns true if sent.
bool sendCombo(const String &line) {
  String t[12];
  int nt = 0, start = 0;
  for (int i = 0; i <= (int)line.length(); i++) {
    if (i == (int)line.length() || line[i] == ' ') {
      if (i > start && nt < 12) t[nt++] = line.substring(start, i);
      start = i + 1;
    }
  }
  if (nt == 0) return false;

  int codes[12], nc = 0;
  for (int i = 0; i < nt; i++) {
    int c = resolveKey(t[i]);
    if (c >= 0) codes[nc++] = c;
  }
  if (nc == 0) return false;

  for (int i = 0; i < nc - 1; i++) Keyboard.press(codes[i]);
  Keyboard.press(codes[nc - 1]);
  delay(5);
  Keyboard.release(codes[nc - 1]);
  Keyboard.releaseAll();
  keysSent++;
  return true;
}

// ---- Unicode / emoji fallback --------------------------------------------
// A HID keyboard has no Unicode report, so emoji cannot be typed directly.
// Instead: put the UTF-8 text on the target's clipboard with a one-line shell
// command, then paste it. Desktop targets only.
static String base64Encode(const String &in) {
  static const char tbl[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  String out;
  out.reserve(((in.length() + 2) / 3) * 4);
  unsigned i = 0;
  // Encode whole 3-byte groups first. Doing this with uint32_t and explicit
  // shifts avoids the signed-overflow / negative-shift UB of the usual
  // "val = (val << 8) + byte" snippet, which produced corrupt base64 for
  // anything longer than a few characters.
  while (i + 2 < in.length()) {
    uint32_t v = ((uint32_t)(uint8_t)in[i] << 16) |
                 ((uint32_t)(uint8_t)in[i + 1] << 8) |
                  (uint32_t)(uint8_t)in[i + 2];
    out += tbl[(v >> 18) & 0x3F];
    out += tbl[(v >> 12) & 0x3F];
    out += tbl[(v >> 6) & 0x3F];
    out += tbl[v & 0x3F];
    i += 3;
  }
  unsigned rem = in.length() - i;
  if (rem == 1) {
    uint32_t v = (uint32_t)(uint8_t)in[i] << 16;
    out += tbl[(v >> 18) & 0x3F];
    out += tbl[(v >> 12) & 0x3F];
    out += '=';
    out += '=';
  } else if (rem == 2) {
    uint32_t v = ((uint32_t)(uint8_t)in[i] << 16) |
                 ((uint32_t)(uint8_t)in[i + 1] << 8);
    out += tbl[(v >> 18) & 0x3F];
    out += tbl[(v >> 12) & 0x3F];
    out += tbl[(v >> 6) & 0x3F];
    out += '=';
  }
  return out;
}

void typeUnicodeViaClipboard(const String &text) {
  String b = base64Encode(text);
  if (unicodeOS == 1) {
    // macOS: open Spotlight -> Terminal, copy via pbcopy, paste.
    sendCombo("GUI SPACE"); hidPump(600);
    typeString("Terminal"); tapKey(KEY_RETURN); hidPump(1500);
    typeString("printf '" + b + "' | base64 -d | pbcopy");
    tapKey(KEY_RETURN); hidPump(600);
    sendCombo("GUI v");
  } else if (unicodeOS == 2) {
    // Linux: open a terminal, copy via xclip, paste.
    sendCombo("CTRL ALT t"); hidPump(1500);
    typeString("printf '" + b + "' | base64 -d | xclip -selection clipboard");
    tapKey(KEY_RETURN); hidPump(600);
    sendCombo("CTRL v");
  } else {
    // Windows: Run box -> PowerShell Set-Clipboard, paste.
    sendCombo("GUI r"); hidPump(500);
    typeString("powershell -NoProfile -WindowStyle Hidden -Command \"$s=[Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('" + b + "')); Set-Clipboard -Value $s\"");
    tapKey(KEY_RETURN); hidPump(1500);
    sendCombo("CTRL v");
  }
}

// ---------------------------------------------------------------------------
//  Job queue
// ---------------------------------------------------------------------------
bool enqueue(const String &l) {
  if (jobCount >= JOB_MAX) return false;
  if (jobBytes + l.length() > JOB_BYTES_MAX) return false;
  jobQueue[jobTail] = l;
  jobTail = (jobTail + 1) % JOB_MAX;
  jobCount++;
  jobBytes += l.length();
  return true;
}

bool dequeue(String &l) {
  if (jobCount <= 0) return false;
  l = jobQueue[jobHead];
  jobBytes -= jobQueue[jobHead].length();
  jobHead = (jobHead + 1) % JOB_MAX;
  jobCount--;
  return true;
}

void clearQueue() {
  jobHead = jobTail = 0;
  jobCount = 0;
  jobBytes = 0;
  queueRunning = false;
}

int enqueuePayload(const String &body, int *dropped) {
  int count = 0, drop = 0, start = 0;
  int n = body.length();
  for (int i = 0; i <= n; i++) {
    if (i == n || body[i] == '\n') {
      String line = body.substring(start, i);
      if (line.endsWith("\r")) line.remove(line.length() - 1);
      if (line.length() > 0) {
        if (enqueue(line)) count++; else drop++;
      }
      start = i + 1;
    }
  }
  if (dropped) *dropped = drop;
  return count;
}

// ---------------------------------------------------------------------------
//  Shared HID helpers
// ---------------------------------------------------------------------------
static String jsonEscape(const String &s) {
  String o; o.reserve(s.length() + 8);
  for (unsigned i = 0; i < s.length() && i < 60; i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if (c == '\n') o += "\\n";
    else if (c == '\r') o += "\\r";
    else if ((uint8_t)c >= 0x20) o += c;
  }
  return o;
}

// HOLD keeps modifier/keys pressed across following payload lines.
static void holdKeys(const String &line) {
  String t[12]; int nt = 0, start = 0;
  for (int i = 0; i <= (int)line.length() && nt < 12; i++) {
    if (i == (int)line.length() || line[i] == ' ') {
      if (i > start) t[nt++] = line.substring(start, i);
      start = i + 1;
    }
  }
  for (int i = 0; i < nt && heldCount < 12; i++) {
    int c = resolveKey(t[i]);
    if (c < 0) continue;
    bool dup = false;
    for (int j = 0; j < heldCount; j++) if (heldCodes[j] == (uint8_t)c) dup = true;
    if (dup) continue;
    Keyboard.press((uint8_t)c);
    heldCodes[heldCount++] = (uint8_t)c;
    keysSent++;
  }
}

static void releaseHeld() {
  for (int i = 0; i < heldCount; i++) Keyboard.release(heldCodes[i]);
  heldCount = 0;
  Keyboard.releaseAll();   // safety net for stuck combo keys
}

static void releaseTokens(const String &line) {
  String t[12]; int nt = 0, start = 0;
  for (int i = 0; i <= (int)line.length() && nt < 12; i++) {
    if (i == (int)line.length() || line[i] == ' ') {
      if (i > start) t[nt++] = line.substring(start, i);
      start = i + 1;
    }
  }
  for (int i = 0; i < nt; i++) {
    int c = resolveKey(t[i]);
    if (c < 0) continue;
    Keyboard.release((uint8_t)c);
    for (int j = 0; j < heldCount; j++) {
      if (heldCodes[j] == (uint8_t)c) {
        for (int k = j; k + 1 < heldCount; k++) heldCodes[k] = heldCodes[k + 1];
        heldCount--;
        break;
      }
    }
  }
}

// Every payload start restores the animation layer and resets progress.
static void beginRun(int lines, bool countPayload) {
  if (lines <= 0) return;
  queueRunning = true;
  if (countPayload) payloadsRun++;
  runTotalLines = lines;
  runDoneLines = 0;
  currentLine = "";
  if (dispMode != DM_MENU) { dispMode = DM_ANIM; animNextAt = 0; }
}

// ---------------------------------------------------------------------------
//  DuckyScript line executor
// ---------------------------------------------------------------------------
// Mouse.move() takes int8 deltas; a bigger value wraps and sends the pointer
// the wrong way, so split large moves into <=127 steps.
void mouseMoveChunked(int dx, int dy, int sc) {
  while (dx || dy || sc) {
    int8_t sx = (int8_t)constrain(dx, -127, 127);
    int8_t sy = (int8_t)constrain(dy, -127, 127);
    int8_t sw = (int8_t)constrain(sc, -127, 127);
    Mouse.move(sx, sy, sw);
    dx -= sx; dy -= sy; sc -= sw;
    displayTick();     // animation survives a large pointer move
    delay(5);
  }
}

void executeLine(String line) {
  line.trim();
  if (line.length() == 0) return;

  int sp = line.indexOf(' ');
  String cmd = (sp < 0) ? line : line.substring(0, sp);
  String arg = (sp < 0) ? String("") : line.substring(sp + 1);
  arg.trim();
  String CMD = asciiUpper(cmd);

  if (line.startsWith("//")) return;         // comment, no space needed
  if (CMD == "REM" || CMD == "//") return;

  // Remember the last real command so REPEAT works for STRING and key combos.
  if (CMD != "REPEAT") lastLine = line;

  // Delay values from a payload are clamped exactly like the web config so a
  // typo (or a negative number, which wraps to ~4 billion as unsigned) cannot
  // stall the queue for hours.
  if (CMD == "DEFAULTDELAY" || CMD == "DEFAULT_DELAY") {
    lineDelay = (unsigned long)constrain(arg.toInt(), 0, 10000);
    return;
  }
  if (CMD == "DEFAULTSTRINGDELAY" || CMD == "DEFAULT_STRING_DELAY" ||
      CMD == "STRINGDELAY") {
    stringDelay = (unsigned long)constrain(arg.toInt(), 0, 1000);
    return;
  }
  if (CMD == "DELAY") {
    unsigned long ms = (unsigned long)arg.toInt();
    if (ms > 3600000UL) ms = 3600000UL;          // 1 h hard cap
    unsigned long end = millis() + ms;
    while ((long)(millis() - end) < 0) {
      server.handleClient();
      displayTick();   // DELAY never freezes the OLED animation
      // STOP clears the queue and flips queueRunning off; let it abort a long
      // delay instead of leaving the board unresponsive for minutes.
      if (!queueRunning && jobCount == 0) break;
      delay(1);
    }
    return;
  }
  if (CMD == "STRING")   { typeString(arg); return; }
  if (CMD == "STRINGLN") { typeString(arg); tapKey(KEY_RETURN); return; }
  if (CMD == "UNICODE") {
    // UNICODE <text>           -> clipboard fallback for the selected OS
    // UNICODE WIN|MAC|LINUX <text> -> force a target OS for this line
    String lo = asciiUpper(arg);
    if (lo.startsWith("WIN "))        { uint8_t o = unicodeOS; unicodeOS = 0; typeUnicodeViaClipboard(arg.substring(4)); unicodeOS = o; }
    else if (lo.startsWith("MAC "))   { uint8_t o = unicodeOS; unicodeOS = 1; typeUnicodeViaClipboard(arg.substring(4)); unicodeOS = o; }
    else if (lo.startsWith("LINUX ")) { uint8_t o = unicodeOS; unicodeOS = 2; typeUnicodeViaClipboard(arg.substring(6)); unicodeOS = o; }
    else                              { typeUnicodeViaClipboard(arg); }
    return;
  }
  if (CMD == "HOLD") { holdKeys(arg); return; }
  if (CMD == "RELEASE") {
    if (arg.length()) releaseTokens(arg); else releaseHeld();
    return;
  }
  if (CMD == "REPEAT") {
    // REPEAT <n>              -> repeat the previous command
    // REPEAT <n> <command>    -> inline repeat (no need for a prior line)
    int sp2 = arg.indexOf(' ');
    String cnt = (sp2 < 0) ? arg : arg.substring(0, sp2);
    String body = (sp2 < 0) ? String("") : arg.substring(sp2 + 1);
    body.trim();
    int r = cnt.toInt();
    String what = body.length() ? body : lastLine;
    if (what.length()) lastLine = what;
    if (r > 0 && what.length()) {
      if (r > JOB_MAX) r = JOB_MAX;
      for (int i = 0; i < r && jobCount < JOB_MAX; i++) enqueue(what);
    }
    return;
  }
  if (CMD == "MOUSE" || CMD == "MOUSEMOVE") {
    // MOUSE <dx> <dy> [scroll]
    int v[3] = {0, 0, 0};
    int n = 0, start = 0;
    for (int i = 0; i <= (int)arg.length() && n < 3; i++) {
      if (i == (int)arg.length() || arg[i] == ' ') {
        if (i > start) v[n++] = arg.substring(start, i).toInt();
        start = i + 1;
      }
    }
    if (n >= 2) mouseMoveChunked(v[0], v[1], v[2]);
    return;
  }
  if (CMD == "CLICK" || CMD == "MOUSECLICK") {
    String b = asciiUpper(arg);
    uint8_t btn = MOUSE_LEFT;
    if (b == "RIGHT")       btn = MOUSE_RIGHT;
    else if (b == "MIDDLE") btn = MOUSE_MIDDLE;
    Mouse.click(btn);
    delay(20);
    Mouse.release(btn);
    return;
  }

  sendCombo(line);
}
// ---------------------------------------------------------------------------
//  HTTP handlers
// ---------------------------------------------------------------------------
void handleRoot() {
  // The page changes with every firmware flash; stop phones from serving a
  // stale cached copy after an update.
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.send_P(200, "text/html", WEB_UI);
}

void handleStatus() {
  unsigned long sec = millis() / 1000;
  int ai = (animIndex >= 0 && animIndex < ANIMATION_COUNT) ? animIndex : 0;
  String cur = jsonEscape(currentLine);
  char buf[900];
  snprintf(buf, sizeof(buf),
    "{\"ssid\":\"%s\",\"ip\":\"%s\",\"clients\":%d,"
    "\"queue\":%d,\"running\":%s,\"payloads\":%lu,"
    "\"keys\":%lu,\"chars\":%lu,\"stringDelay\":%lu,\"lineDelay\":%lu,"
    "\"uptime\":\"%02lu:%02lu:%02lu\",\"heap\":%lu,"
    "\"mode\":\"%s\",\"anim\":%d,\"animName\":\"%s\",\"animCount\":%d,"
    "\"uniSkip\":%lu,\"current\":\"%s\",\"done\":%d,\"total\":%d}",
    AP_SSID, WiFi.softAPIP().toString().c_str(), WiFi.softAPgetStationNum(),
    jobCount, queueRunning ? "true" : "false", payloadsRun,
    keysSent, charsTyped, stringDelay, lineDelay,
    sec / 3600, (sec % 3600) / 60, sec % 60, (unsigned long)ESP.getFreeHeap(),
    dispModeName(), ai, ANIMATIONS[ai].name, ANIMATION_COUNT,
    unicodeSkipped, cur.c_str(), runDoneLines, runTotalLines);
  server.send(200, "application/json", buf);
}

void handleRun() {
  if (!server.hasArg("plain")) {
    server.send(400, "application/json", "{\"error\":\"empty body\"}");
    return;
  }
  String body = server.arg("plain");
  if (body.length() > MAX_BODY) {
    server.send(413, "application/json", "{\"error\":\"payload too large\"}");
    return;
  }
  int dropped = 0;
  int lines = enqueuePayload(body, &dropped);
  beginRun(lines, true);
  char buf[128];
  snprintf(buf, sizeof(buf),
           "{\"ok\":true,\"queued\":%d,\"dropped\":%d,\"pending\":%d}",
           lines, dropped, jobCount);
  server.send(200, "application/json", buf);
}

void handleType() {
  if (!server.hasArg("plain")) {
    server.send(400, "application/json", "{\"error\":\"empty body\"}");
    return;
  }
  // Quick Type is a single STRING job: collapse newlines so a pasted
  // multi-line blob cannot turn its tail into DuckyScript commands.
  String body = server.arg("plain");
  if (body.length() > MAX_BODY) {
    server.send(413, "application/json", "{\"error\":\"text too large\"}");
    return;
  }
  body.replace("\r", " ");
  body.replace("\n", " ");
  bool enter = server.hasArg("enter") && server.arg("enter") == "1";
  if (jobCount >= JOB_MAX) {
    server.send(429, "application/json", "{\"error\":\"queue full\"}");
    return;
  }
  if (!enqueue(String("STRING ") + body)) {
    server.send(429, "application/json", "{\"error\":\"queue full\"}");
    return;
  }
  if (enter) enqueue("ENTER");
  beginRun(enter ? 2 : 1, true);
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"ok\":true,\"pending\":%d}", jobCount);
  server.send(200, "application/json", buf);
}

// POST /api/unicode?os=win|mac|linux   body = UTF-8 text
// Queues a UNICODE line: the target's own shell puts the text on the
// clipboard, then the keyboard pastes it. Desktop targets only.
void handleUnicode() {
  if (!server.hasArg("plain")) {
    server.send(400, "application/json", "{\"error\":\"empty body\"}");
    return;
  }
  String os = server.hasArg("os") ? server.arg("os") : "";
  os.toLowerCase();
  if      (os == "mac" || os == "macos") unicodeOS = 1;
  else if (os == "linux")                unicodeOS = 2;
  else if (os == "win" || os == "windows") unicodeOS = 0;

  String body = server.arg("plain");
  if (body.length() > MAX_BODY) {
    server.send(413, "application/json", "{\"error\":\"text too large\"}");
    return;
  }
  body.replace("\r", " ");
  body.replace("\n", " ");
  if (body.length() == 0) {
    server.send(400, "application/json", "{\"error\":\"no text\"}");
    return;
  }
  if (jobCount >= JOB_MAX) {
    server.send(429, "application/json", "{\"error\":\"queue full\"}");
    return;
  }

  const char *tok = (unicodeOS == 1) ? "MAC " : (unicodeOS == 2) ? "LINUX " : "WIN ";
  if (!enqueue(String("UNICODE ") + tok + body)) {
    server.send(429, "application/json", "{\"error\":\"queue full\"}");
    return;
  }
  beginRun(1, true);
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"ok\":true,\"os\":%u,\"pending\":%d}",
           (unsigned)unicodeOS, jobCount);
  server.send(200, "application/json", buf);
}

void handleKey() {
  String k = server.hasArg("k") ? server.arg("k") : server.arg("plain");
  k.trim();
  if (k.length() == 0) {
    server.send(400, "application/json", "{\"error\":\"no key\"}");
    return;
  }
  if (!enqueue(k)) {
    server.send(429, "application/json", "{\"error\":\"queue full\"}");
    return;
  }
  beginRun(1, true);
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleMouse() {
  int dx = server.hasArg("dx") ? server.arg("dx").toInt() : 0;
  int dy = server.hasArg("dy") ? server.arg("dy").toInt() : 0;
  int sc = server.hasArg("scroll") ? server.arg("scroll").toInt() : 0;
  String click = server.hasArg("click") ? server.arg("click") : "";
  // Bound the request so a single call cannot block the server for long.
  dx = constrain(dx, -1000, 1000);
  dy = constrain(dy, -1000, 1000);
  sc = constrain(sc, -1000, 1000);
  if (dx || dy || sc) mouseMoveChunked(dx, dy, sc);
  if (click == "left")        Mouse.click(MOUSE_LEFT);
  else if (click == "right")  Mouse.click(MOUSE_RIGHT);
  else if (click == "middle") Mouse.click(MOUSE_MIDDLE);
  Mouse.release(MOUSE_LEFT);
  Mouse.release(MOUSE_RIGHT);
  Mouse.release(MOUSE_MIDDLE);
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleStop() {
  clearQueue();
  releaseHeld();
  currentLine = "";
  server.send(200, "application/json", "{\"ok\":true,\"queue\":0}");
}

void handleConfig() {
  if (server.hasArg("stringDelay")) {
    long v = server.arg("stringDelay").toInt();
    stringDelay = (unsigned long)constrain(v, 0, 1000);
  }
  if (server.hasArg("lineDelay")) {
    long v = server.arg("lineDelay").toInt();
    lineDelay = (unsigned long)constrain(v, 0, 10000);
  }
  char buf[96];
  snprintf(buf, sizeof(buf),
           "{\"ok\":true,\"stringDelay\":%lu,\"lineDelay\":%lu}",
           stringDelay, lineDelay);
  server.send(200, "application/json", buf);
}

// ---- display API (animation / off) ----
void handleDisplay() {
  String m = server.hasArg("mode") ? server.arg("mode") : "";
  m.toLowerCase();
  bootAnimFinish();                   // web control takes over from the boot splash
  oledMessageClear();                 // anim / off always drops a custom message
  oledDrawClear();                    // ...and a custom bitmap

  if (m == "anim") {
    dispMode = DM_ANIM;
    if (server.hasArg("i")) {
      animIndex = server.arg("i").toInt();
      if (animIndex < 0) animIndex = 0;
      if (animIndex >= ANIMATION_COUNT) animIndex = ANIMATION_COUNT - 1;
      animFrame = 0;
      animNextAt = 0;
    }
  } else if (m == "off") {
    dispMode = DM_OFF;
    if (displayOk) { display.clearDisplay(); display.display(); }
  }

  int ai = (animIndex >= 0 && animIndex < ANIMATION_COUNT) ? animIndex : 0;
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"ok\":true,\"mode\":\"%s\",\"anim\":%d}",
           dispModeName(), ai);
  server.send(200, "application/json", buf);
}

// ---- custom OLED message: POST raw body text, ?ms=duration (0 = persistent) ----
void handleMessage() {
  String mode = server.hasArg("mode") ? server.arg("mode") : "";
  mode.toLowerCase();
  if (mode == "clear" || !server.hasArg("plain") || server.arg("plain").length() == 0) {
    oledMessageClear();
    server.send(200, "application/json", "{\"ok\":true,\"mode\":\"anim\"}");
    return;
  }

  unsigned long ms = 10000;                       // default 10 seconds
  if (server.hasArg("ms")) {
    long v = server.arg("ms").toInt();
    if (v == 0) ms = 0;                           // keep until cleared
    else if (v > 0 && v <= 3600000) ms = (unsigned long)v;
  }

  int style = 0;                                  // card / terminal / big / banner
  if (server.hasArg("style")) {
    String s = server.arg("style");
    s.toLowerCase();
    if (s == "terminal") style = 1;
    else if (s == "big") style = 2;
    else if (s == "banner") style = 3;
  }

  oledMessageStart(server.arg("plain"), ms, style);
  char buf[112];
  snprintf(buf, sizeof(buf),
           "{\"ok\":true,\"mode\":\"message\",\"chars\":%d,\"ms\":%lu,\"style\":%d}",
           (int)oledMsg.length(), ms, oledMsgStyle);
  server.send(200, "application/json", buf);
}

// ---- custom OLED bitmap: POST 1024-byte 128x64 canvas as base64 ------------
void handleDraw() {
  String mode = server.hasArg("mode") ? server.arg("mode") : "";
  mode.toLowerCase();
  if (mode == "clear") {
    oledDrawClear();
    server.send(200, "application/json", "{\"ok\":true,\"mode\":\"anim\"}");
    return;
  }
  if (!server.hasArg("plain") || !oledDrawLoad(server.arg("plain"))) {
    server.send(400, "application/json",
                "{\"ok\":false,\"error\":\"expected 1024-byte base64 bitmap\"}");
    return;
  }

  bootAnimFinish();
  oledMessageClear();
  dispMode = DM_DRAW;
  oledDrawShow();
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"ok\":true,\"mode\":\"draw\",\"bytes\":%d}",
           (int)sizeof(oledDrawBits));
  server.send(200, "application/json", buf);
}

void handleReboot() {
  server.send(200, "application/json", "{\"ok\":true}");
  delay(200);
  ESP.restart();
}

String portalRedirectUrl() {
  if (String(PORTAL_REDIRECT_URL).length() > 0) return String(PORTAL_REDIRECT_URL);
  return String("http://") + WiFi.softAPIP().toString() + "/";
}

// Wildcard DNS sends every hostname to this AP, so OS captive-portal probes
// and any URL a client opens land here and get bounced to the control page.
void handleNotFound() {
  server.sendHeader("Location", portalRedirectUrl(), true);
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  server.send(302, "text/plain", " ");
}

static void touchRunSelected() {
  const TouchPreset &p = TOUCH_PRESETS[touchSel];
  int dropped = 0;
  int queued = enqueuePayload(String(p.script), &dropped);
  beginRun(queued, true);
  Serial.printf("[TOUCH] run preset %d '%s' queued=%d dropped=%d\n",
                touchSel, p.name, queued, dropped);
}

static void animAdvance() {
  if (ANIMATION_COUNT <= 0) return;
  dispMode = DM_ANIM;                 // a tap also wakes the panel from DM_OFF
  animIndex = (animIndex + 1) % ANIMATION_COUNT;
  animFrame = 0;
  animNextAt = 0;                     // draw the new animation immediately
  Serial.printf("[TOUCH] animation %d/%d '%s'\n",
                animIndex + 1, ANIMATION_COUNT, ANIMATIONS[animIndex].name);
}

// ---------------------------------------------------------------------------
//  3-tap OLED menu
// ---------------------------------------------------------------------------
static String menuNote = "";
static unsigned long menuNoteAt = 0;

static const char *menuTitle() {
  switch (menuScreen) {
    case MS_HID:      return "HID ATTACKS";
    case MS_SETTINGS: return "SETTINGS";
    case MS_ANIM:     return "ANIMATIONS";
    case MS_STATUS:   return "STATUS";
    default:          return "MAIN MENU";
  }
}

static int menuCount() {
  switch (menuScreen) {
    case MS_ROOT:     return 4;                       // HID / ANIM / STATUS / SETTINGS
    case MS_HID:      return TOUCH_PRESET_COUNT + 1;  // presets + BACK
    case MS_SETTINGS: return 4;
    case MS_ANIM:     return 3;                       // PREV / NEXT / BACK
    default:          return 1;                       // info screens: BACK only
  }
}

static String menuLabel(int i) {
  switch (menuScreen) {
    case MS_ROOT:
      if (i == 0) return "HID ATTACKS";
      if (i == 1) return "ANIMATIONS";
      if (i == 2) return "STATUS";
      return "SETTINGS";
    case MS_HID:
      if (i < TOUCH_PRESET_COUNT) return String(i + 1) + "." + TOUCH_PRESETS[i].name;
      return "BACK";
    case MS_SETTINGS:
      if (i == 0) return "RESTART";
      if (i == 1) return "ANIMATIONS";
      if (i == 2) return "STATUS";
      return "BACK";
    case MS_ANIM:
      if (i == 0) return "< PREV";
      if (i == 1) return "NEXT >";
      return "BACK";
    default:
      return "BACK";
  }
}

static void menuClose() {
  dispMode = DM_ANIM;
  animNextAt = 0;                  // redraw the animation immediately
  menuDirty = true;
  Serial.println("[MENU] closed");
}

static void menuOpen() {
  menuScreen = MS_ROOT;
  menuIndex = 0;
  dispMode = DM_MENU;
  animNextAt = 0;
  menuDirty = true;
  Serial.println("[MENU] opened (3 taps)");
}

static void menuBack() {
  switch (menuScreen) {
    case MS_ROOT:     menuClose(); return;
    case MS_HID:      menuScreen = MS_ROOT; menuIndex = 0; break;
    case MS_ANIM:     menuScreen = MS_ROOT; menuIndex = 1; break;
    case MS_STATUS:   menuScreen = MS_ROOT; menuIndex = 2; break;
    case MS_SETTINGS: menuScreen = MS_ROOT; menuIndex = 3; break;
  }
  menuDirty = true;
}

static void menuSelect() {
  switch (menuScreen) {
    case MS_ROOT:
      if (menuIndex == 0) menuScreen = MS_HID;
      else if (menuIndex == 1) menuScreen = MS_ANIM;
      else if (menuIndex == 2) menuScreen = MS_STATUS;
      else menuScreen = MS_SETTINGS;
      menuIndex = 0;
      break;

    case MS_HID:
      if (menuIndex < TOUCH_PRESET_COUNT) {
        touchSel = menuIndex;
        touchRunSelected();
        menuClose();               // back to animation once the payload is queued
        return;
      }
      menuBack();
      return;

    case MS_SETTINGS:
      if (menuIndex == 0) {        // RESTART
        if (displayOk) {
          display.clearDisplay();
          display.setCursor(3, 26);
          display.print("RESTARTING DEVICE...");
          display.display();
        }
        delay(200);
        ESP.restart();
        return;
      } else if (menuIndex == 1) {
        menuScreen = MS_ANIM; menuIndex = 0;
      } else if (menuIndex == 2) {
        menuScreen = MS_STATUS; menuIndex = 0;
      } else {
        menuBack(); return;
      }
      break;

    case MS_ANIM:
      if (ANIMATION_COUNT > 0) {
        if (menuIndex == 0) animIndex = (animIndex - 1 + ANIMATION_COUNT) % ANIMATION_COUNT;
        else if (menuIndex == 1) animIndex = (animIndex + 1) % ANIMATION_COUNT;
        else { menuBack(); return; }
        animFrame = 0;
        animNextAt = 0;            // animation preview resumes after menu closes
      }
      break;

    default:                       // STATUS info screen
      menuBack();
      return;
  }
  menuDirty = true;
}

static void menuDraw() {
  if (!displayOk) return;
  display.clearDisplay();
  display.setTextSize(1);

  // inverted title bar
  display.fillRect(0, 0, DISP_W, 11, SH110X_WHITE);
  display.setTextColor(SH110X_BLACK);
  display.setCursor(3, 2);
  display.print(menuTitle());
  char pos[12];
  snprintf(pos, sizeof(pos), "%d/%d", menuIndex + 1, menuCount());
  display.setCursor(DISP_W - 6 - strlen(pos), 2);
  display.print(pos);
  display.setTextColor(SH110X_WHITE);

  if (menuScreen == MS_STATUS) {
    unsigned long sec = millis() / 1000;
    char buf[32];
    display.setCursor(3, 17); display.print("SSID "); display.print(AP_SSID);
    display.setCursor(3, 27); display.print("IP   "); display.print(WiFi.softAPIP().toString());
    snprintf(buf, sizeof(buf), "QUEUE %d RUN %s CL %d",
             jobCount, queueRunning ? "Y" : "N", WiFi.softAPgetStationNum());
    display.setCursor(3, 37); display.print(buf);
    snprintf(buf, sizeof(buf), "UP %02lu:%02lu:%02lu H %lu",
             sec / 3600, (sec % 3600) / 60, sec % 60, (unsigned long)ESP.getFreeHeap());
    display.setCursor(3, 47); display.print(buf);
    display.setCursor(3, 56); display.print("3=BACK / HOLD=EXIT");
  } else {
    int n = menuCount();
    int top = 0;
    if (n > 4) {
      top = menuIndex - 1;
      if (top < 0) top = 0;
      if (top > n - 4) top = n - 4;
    }
    for (int r = 0; r < 4 && (top + r) < n; r++) {
      int i = top + r;
      if (i == menuIndex) {
        display.fillRect(0, 13 + r * 10, DISP_W, 9, SH110X_WHITE);
        display.setTextColor(SH110X_BLACK);
      }
      display.setCursor(6, 14 + r * 10);
      display.print(" ");
      display.print(menuLabel(i));
      display.setTextColor(SH110X_WHITE);
    }
    if (menuScreen == MS_ANIM && ANIMATION_COUNT > 0) {
      int ai = (animIndex >= 0 && animIndex < ANIMATION_COUNT) ? animIndex : 0;
      display.setCursor(3, 46);
      display.print("NOW: ");
      display.print(ANIMATIONS[ai].name);
    } else if (menuNote.length() > 0 && (millis() - menuNoteAt) < 4000) {
      display.setCursor(3, 46);
      display.print(menuNote.substring(0, 20));
    }
    display.setCursor(3, 56); display.print("1=NEXT 2=OK 3=BACK");
  }
  display.setTextColor(SH110X_WHITE);
  display.display();
}

static void menuTick(unsigned long now) {
  if (!displayOk) return;
  if (menuNote.length() > 0 && (long)(now - menuNoteAt) >= 4000) {
    menuNote = "";
    menuDirty = true;
  }
  // Status screen refreshes once a second; others only redraw on state change.
  if (menuDirty || (menuScreen == MS_STATUS && (long)(now - menuRefreshAt) >= 1000)) {
    menuDraw();
    menuDirty = false;
    menuRefreshAt = now;
  }
}

static void touchDispatchTaps(int taps) {
  if (bootAnimActive) {               // any gesture skips the one-time boot splash
    bootAnimFinish();
    return;
  }
  if (dispMode == DM_MENU) {
    if (taps == 1) {
      menuIndex = (menuIndex + 1) % menuCount();
      menuDirty = true;
    } else if (taps == 2) {
      menuSelect();
    } else {
      menuBack();                  // 3+ taps: back one level / exit menu
    }
    Serial.printf("[TOUCH] menu screen=%d index=%d taps=%d\n", menuScreen, menuIndex, taps);
    return;
  }

  if (taps == 1) {
    animAdvance();
  } else if (taps == 2) {
    touchRunSelected();
  } else {
    menuOpen();
  }
}

static void touchTick() {
  // TTP223 digital OUT: HIGH on touch by default (auto-detected at boot).
  bool isDown = (digitalRead(TOUCH_PIN) == (touchActiveHigh ? HIGH : LOW));
  unsigned long now = millis();

  // Debounce only the press edge; accept releases immediately so quick
  // 3-tap bursts are never swallowed by the debounce window.
  bool edge = (isDown != touchDown) &&
              (!isDown || (now - touchLastChange) >= TOUCH_DEBOUNCE_MS);
  if (edge) {
    touchLastChange = now;
    touchDown = isDown;
    if (touchDown) {
      touchDownAt = now;
      touchLongFired = false;
      Serial.println("[TOUCH] down");
    } else if (!touchLongFired && (now - touchDownAt) < TOUCH_LONG_MS) {
      // Count the tap now; dispatch only after the burst settles so a 3-tap
      // never fires the 1-tap or 2-tap action first.
      tapBurst++;
      tapLastAt = now;
      Serial.printf("[TOUCH] tap %d\n", tapBurst);
    }
  }

  if (touchDown && !touchLongFired && (now - touchDownAt) >= TOUCH_LONG_MS) {
    touchLongFired = true;
    tapBurst = 0;
    clearQueue();
    releaseHeld();
    currentLine = "";
    if (dispMode == DM_MENU) menuClose();
    Serial.println("[TOUCH] long press: queue stopped / keys released / menu closed");
  }

  if (tapBurst > 0 && !touchDown && (now - tapLastAt) >= TAP_WINDOW_MS) {
    int taps = tapBurst;
    tapBurst = 0;
    touchDispatchTaps(taps);
  }
}

void displayTick() {
  if (!displayOk) return;
  if (bootAnimActive) { bootAnimTick(millis()); return; }  // boot splash plays once
  if (dispMode == DM_ANIM) animTick(millis());
  else if (dispMode == DM_MESSAGE) oledMessageTick(millis());
  else if (dispMode == DM_MENU) menuTick(millis());
  // DM_DRAW / DM_OFF: static frame already on the panel, nothing to tick.
}

// Keep the boot splash moving while setup() waits on sensor / WiFi init, so
// the animation runs from power-up instead of only after the AP comes online.
static void bootDelay(unsigned long ms) {
  unsigned long end = millis() + ms;
  while ((long)(millis() - end) < 0) {
    bootAnimTick(millis());
    delay(1);
  }
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(300);

  if (STATUS_LED >= 0) {
    pinMode(STATUS_LED, OUTPUT);
    digitalWrite(STATUS_LED, LOW);
  }

  setenv("TZ", "UTC0", 1);
  tzset();

  // ---- display ----
  displayInit();

  // ---- touch sensor: TTP223 digital OUT on GPIO7 ----
  pinMode(TOUCH_PIN, INPUT_PULLDOWN);
  bootDelay(600);                   // TTP223 power-on calibration + boot splash
  // Standard modules idle LOW and go HIGH on touch. If the module is wired
  // active-low it drives HIGH at idle, so detect that and invert.
  touchActiveHigh = (digitalRead(TOUCH_PIN) == LOW);

  // ---- USB HID: enumerate as keyboard + mouse on the host ----
  USB.begin();
  Keyboard.begin();
  Mouse.begin();
  Serial.println("[HID] USB keyboard+mouse ready");

  // ---- WiFi AP ----
  // Right after a flash the first boot can race WiFi/NVS/RF init and softAP()
  // silently returns false. Retry, then self-reboot a bounded number of times
  // so the AP always comes up without a manual button press.
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  bool apOk = false;
  for (int attempt = 0; attempt < 12 && !apOk; ++attempt) {
    apOk = WiFi.softAP(AP_SSID, AP_PASS, AP_CHANNEL);
    if (!apOk) bootDelay(250);
  }
  if (!apOk) {
    Serial.println("[WiFi] AP start failed - rebooting");
    if (apBootRetries < 3) {
      apBootRetries++;
      delay(200);
      ESP.restart();
    }
    apBootRetries = 0;   // give up after 3 clean tries, don't loop forever
  } else {
    apBootRetries = 0;
    Serial.print("[WiFi] AP \""); Serial.print(AP_SSID);
    Serial.print("\" -> http://"); Serial.println(WiFi.softAPIP());
  }

  // ---- Captive portal: answer every DNS query with our own AP IP ----
  if (apOk) {
    dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
    Serial.println("[DNS] captive portal active");
  }

  // ---- Web server ----
  server.on("/",            HTTP_GET,  handleRoot);
  server.on("/api/status",  HTTP_GET,  handleStatus);
  server.on("/api/run",     HTTP_POST, handleRun);
  server.on("/api/type",    HTTP_POST, handleType);
  server.on("/api/unicode", HTTP_POST, handleUnicode);
  server.on("/api/key",     HTTP_POST, handleKey);
  server.on("/api/mouse",   HTTP_GET,  handleMouse);
  server.on("/api/stop",    HTTP_POST, handleStop);
  server.on("/api/config",  HTTP_GET,  handleConfig);
  server.on("/api/display", HTTP_GET,  handleDisplay);
  server.on("/api/message", HTTP_POST, handleMessage);
  server.on("/api/draw",    HTTP_POST, handleDraw);
  server.on("/api/reboot",  HTTP_POST, handleReboot);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("[HTTP] server started");
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  touchTick();

  if (jobCount > 0 && (long)(millis() - nextJobAt) >= 0) {
    String l;
    if (dequeue(l)) {
      currentLine = l;
      if (runDoneLines < runTotalLines) runDoneLines++;
      executeLine(l);
    }
    nextJobAt = millis() + lineDelay;
  }
  if (jobCount == 0) { queueRunning = false; currentLine = ""; }

  if (STATUS_LED >= 0) digitalWrite(STATUS_LED, queueRunning ? HIGH : LOW);

  displayTick();

  delay(1);
}
