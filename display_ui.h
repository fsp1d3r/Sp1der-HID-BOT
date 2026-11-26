#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

// ---------------------------------------------------------------------------
//  SH1106 128x64 OLED — one-shot boot splash, animation player, 3-tap menu.
//  No QR / XO / clock screens in this build.
// ---------------------------------------------------------------------------

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "animations.h"

#define DISP_W      128
#define DISP_H      64
#define OLED_SDA    8
#define OLED_SCL    9

// defined in the .ino (same translation unit)
extern int           jobCount;
extern bool          queueRunning;

enum DispMode { DM_ANIM, DM_OFF, DM_MENU, DM_MESSAGE, DM_DRAW };

// Screens reachable from the GPIO7 3-tap menu.
enum MenuScreen {
  MS_ROOT = 0, MS_HID, MS_SETTINGS, MS_ANIM, MS_STATUS
};

Adafruit_SH1106G display(DISP_W, DISP_H, &Wire, -1);

bool     displayOk = false;
DispMode dispMode  = DM_ANIM;

int           animIndex  = 0;
int           animFrame  = 0;
unsigned long animNextAt = 0;

// Web-controlled text message replaces the animation loop until it expires
// or is cleared. 0 ms means "keep it until the user clears it".
String        oledMsg      = "";
unsigned long oledMsgUntil = 0;
unsigned long oledMsgTotal = 0;
unsigned long oledMsgNextAt = 0;
bool          oledMsgDirty = true;
int           oledMsgStyle = 0;          // 0 card, 1 terminal, 2 big, 3 banner
static const int OLED_MSG_CHARS = 160;

// Web pixel editor: 1-bit framebuffer, 16 bytes per row, MSB = leftmost pixel.
uint8_t oledDrawBits[DISP_W * DISP_H / 8];   // 1024 bytes

// One-shot "MADE BY SPIDER" splash: plays at boot only, never rotates with the
// 10 normal animations. Any touch (or the web UI) skips straight past it.
bool          bootAnimActive  = true;
int           bootAnimStep    = 0;
unsigned long bootAnimNextAt  = 0;
static const unsigned long BOOT_STEP_MS    = 90;
static const int           BOOT_STEP_COUNT = 30;    // ~2.7 s

// Menu state (driven by touchTick in the sketch).
MenuScreen    menuScreen    = MS_ROOT;
int           menuIndex     = 0;
bool          menuDirty     = true;
unsigned long menuRefreshAt = 0;

const char *dispModeName() {
  if (dispMode == DM_OFF)     return "off";
  if (dispMode == DM_MENU)    return "menu";
  if (dispMode == DM_MESSAGE) return "message";
  if (dispMode == DM_DRAW)    return "draw";
  return "anim";
}

// Tiny spider: body + 8 legs, alternating pose so it wiggles while typing.
static void drawSpider(int cx, int cy, int phase) {
  display.fillCircle(cx, cy + 2, 3, SH110X_WHITE);
  display.fillCircle(cx, cy - 2, 2, SH110X_WHITE);
  for (int s = -1; s <= 1; s += 2) {
    int lift = phase ? 2 : -2;
    display.drawLine(cx + s * 2, cy - 1, cx + s * 7,  cy - 4 + lift, SH110X_WHITE);
    display.drawLine(cx + s * 7, cy - 4 + lift, cx + s * 10, cy - 1, SH110X_WHITE);
    display.drawLine(cx + s * 2, cy,     cx + s * 8,  cy + 1 - lift, SH110X_WHITE);
    display.drawLine(cx + s * 8, cy + 1 - lift, cx + s * 11, cy + 4, SH110X_WHITE);
  }
}

static void bootAnimDraw(int step) {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  drawSpider(64, 12, (step / 3) & 1);

  // "MADE BY" types in first...
  const char l1[] = "MADE BY";
  const int  w1 = (int)sizeof(l1) - 1;
  int n1 = step - 2;  if (n1 < 0) n1 = 0;  if (n1 > w1) n1 = w1;
  display.setTextSize(1);
  display.setCursor((DISP_W - w1 * 6) / 2, 26);
  for (int i = 0; i < n1; i++) display.write(l1[i]);

  // ...then "SPIDER" in large text, with a blinking caret while it types.
  const char l2[] = "SPIDER";
  const int  w2 = (int)sizeof(l2) - 1;
  int n2 = step - 10;  if (n2 < 0) n2 = 0;  if (n2 > w2) n2 = w2;
  display.setTextSize(2);
  display.setCursor((DISP_W - w2 * 12) / 2, 37);
  for (int i = 0; i < n2; i++) display.write(l2[i]);
  if (n2 > 0 && n2 < w2 && (step & 1)) {
    display.setCursor((DISP_W - w2 * 12) / 2 + n2 * 12, 37);
    display.print("_");
  }

  display.setTextSize(1);
  display.setCursor(3, 55);
  display.print("fsp1d3r");
  const char ig[] = "ig/fsp1d3r";
  const int  igw = (int)sizeof(ig) - 1;
  display.setCursor(DISP_W - 3 - igw * 6, 55);
  display.print(ig);
  display.display();
}

void bootAnimFinish() {
  if (!bootAnimActive) return;
  bootAnimActive = false;
  dispMode = DM_ANIM;
  animIndex = 0;
  animFrame = 0;
  animNextAt = 0;
  Serial.println("[OLED] boot splash done - starting animations");
}

void bootAnimTick(unsigned long now) {
  if (!displayOk || !bootAnimActive) return;
  if ((long)(now - bootAnimNextAt) < 0) return;
  if (bootAnimStep >= BOOT_STEP_COUNT) { bootAnimFinish(); return; }
  bootAnimDraw(bootAnimStep++);
  bootAnimNextAt = now + BOOT_STEP_MS;
}

// --- web-controlled OLED message -------------------------------------------
// Four selectable layouts. Rows 62-63 are always reserved for the timer bar.
// UTF-8 bytes cannot be drawn with the SH1106 font, so they become '?'.
enum OledMsgStyle { OMS_CARD = 0, OMS_TERMINAL, OMS_BIG, OMS_BANNER };

static String sanitizeOledMsg(const String &raw) {
  String out;
  out.reserve(OLED_MSG_CHARS + 8);
  for (unsigned i = 0; i < raw.length() && out.length() < OLED_MSG_CHARS; i++) {
    unsigned char c = (unsigned char)raw[i];
    if (c == '\r') continue;
    if (c == '\n' || (c >= 0x20 && c <= 0x7E)) out += (char)c;
    else out += '?';
  }
  return out;
}

static String wrapOledMsg(const String &raw, int cols, int maxLines) {
  String out;
  out.reserve(raw.length() + maxLines);
  int lineLen = 0, lines = 1;
  for (unsigned i = 0; i < raw.length(); i++) {
    char c = raw[i];
    if (c == '\n') {
      if (lines >= maxLines) break;
      out += '\n'; lineLen = 0; lines++; continue;
    }
    out += c; lineLen++;
    if (lineLen >= cols) {
      if (lines >= maxLines) break;
      out += '\n'; lineLen = 0; lines++;
    }
  }
  return out;
}

void oledMessageStart(const String &text, unsigned long ms, int style) {
  bootAnimFinish();                 // a message immediately takes over the panel
  oledMsg      = sanitizeOledMsg(text);
  oledMsgStyle = (style >= OMS_CARD && style <= OMS_BANNER) ? style : OMS_CARD;
  oledMsgTotal = ms;
  oledMsgUntil = (ms > 0) ? (millis() + ms) : 0;
  oledMsgDirty = true;
  oledMsgNextAt = 0;
  dispMode = DM_MESSAGE;
  Serial.printf("[OLED] message: %d chars, style %d, %s\n", oledMsg.length(),
                oledMsgStyle, ms ? "timed" : "persistent");
}

void oledMessageClear() {
  oledMsg = "";
  oledMsgUntil = 0;
  oledMsgTotal = 0;
  oledMsgDirty = false;
  animNextAt = 0;                   // resume the animation immediately
  dispMode = DM_ANIM;
}

// Bottom strip: solid while persistent, draining while timed.
static void msgProgressBar() {
  if (oledMsgTotal == 0) {
    display.fillRect(0, 62, DISP_W, 2, SH110X_WHITE);
    return;
  }
  unsigned long left = (oledMsgUntil > millis()) ? (oledMsgUntil - millis()) : 0;
  int w = (int)((unsigned long)DISP_W * left / oledMsgTotal);
  if (w < 0) w = 0;
  if (w > DISP_W) w = DISP_W;
  if (w > 0) display.fillRect(0, 62, w, 2, SH110X_WHITE);
}

static void msgLabelRow(const char *left, const char *right) {
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(2, 54);
  display.print(left);
  if (right) {
    int rw = 0;
    for (const char *p = right; *p; p++) rw += 6;
    int rx = DISP_W - 2 - rw;
    if (rx < 0) rx = 0;
    display.setCursor(rx, 54);
    display.print(right);
  }
}

static void msgDrawLines(const String &text, int y0, int step, int x0, bool center) {
  int y = y0, start = 0;
  for (int i = 0; i <= (int)text.length() && y < 54; i++) {
    if (i == (int)text.length() || text[i] == '\n') {
      if (i > start) {
        String line = text.substring(start, i);
        int tx = center ? (DISP_W - (int)line.length() * 6) / 2 : x0;
        if (tx < 0) tx = 0;
        display.setCursor(tx, y);
        display.print(line);
      }
      y += step;
      start = i + 1;
    }
  }
}

void oledMessageDraw() {
  if (!displayOk) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  if (oledMsgStyle == OMS_CARD) {
    display.fillRect(0, 0, DISP_W, 9, SH110X_WHITE);
    display.setTextColor(0);                       // black on white header
    display.setCursor(3, 1);
    display.print(" fsp1d3r MSG");
    display.setTextColor(SH110X_WHITE);
    display.drawRect(0, 9, DISP_W, 44, SH110X_WHITE);
    msgDrawLines(wrapOledMsg(oledMsg, 20, 5), 11, 8, 3, false);
    msgLabelRow("MSG", "ig/fsp1d3r");
  } else if (oledMsgStyle == OMS_TERMINAL) {
    display.setCursor(2, 0);
    display.print("> fsp1d3r@hid");
    for (int x = 0; x < DISP_W; x += 4) display.drawPixel(x, 8, SH110X_WHITE);
    String lines = wrapOledMsg(oledMsg, 20, 5);
    msgDrawLines(lines, 11, 8, 2, false);
    if ((millis() / 500) & 1) {                    // blinking caret
      int lastLen = 0;
      for (int i = (int)lines.length() - 1; i >= 0 && lines[i] != '\n'; i--) lastLen++;
      display.setCursor(2 + lastLen * 6, 43);
      display.print("_");
    }
    msgLabelRow("> msg", "ig/fsp1d3r");
  } else if (oledMsgStyle == OMS_BIG) {
    display.setCursor((DISP_W - 7 * 6) / 2, 1);
    display.print("fsp1d3r");
    display.setTextSize(2);
    String lines = wrapOledMsg(oledMsg, 10, 3);
    int y = 12, start = 0;
    for (int i = 0; i <= (int)lines.length() && y <= 44; i++) {
      if (i == (int)lines.length() || lines[i] == '\n') {
        if (i > start) {
          String line = lines.substring(start, i);
          int tx = (DISP_W - (int)line.length() * 12) / 2;
          if (tx < 0) tx = 0;
          display.setCursor(tx, y);
          display.print(line);
        }
        y += 16;
        start = i + 1;
      }
    }
    display.setTextSize(1);
  } else {                                         // OMS_BANNER
    String lines = wrapOledMsg(oledMsg, 16, 4);
    int y = 8, start = 0, row = 0;
    for (int i = 0; i <= (int)lines.length() && row < 4; i++) {
      if (i == (int)lines.length() || lines[i] == '\n') {
        if (i > start) {
          String line = lines.substring(start, i);
          int w = (int)line.length() * 6 + 4;
          int x = (DISP_W - w) / 2;
          if (x < 0) x = 0;
          display.fillRect(x, y, w, 10, SH110X_WHITE);
          display.setTextColor(0);
          display.setCursor(x + 2, y + 1);
          display.print(line);
          display.setTextColor(SH110X_WHITE);
        }
        y += 11;
        row++;
        start = i + 1;
      }
    }
    msgLabelRow("fsp1d3r", "ig/fsp1d3r");
  }

  msgProgressBar();
  display.display();
}

void oledMessageTick(unsigned long now) {
  if (!displayOk) return;
  if (oledMsgUntil > 0 && (long)(now - oledMsgUntil) >= 0) {
    oledMessageClear();
    return;
  }
  if (!oledMsgDirty && (long)(now - oledMsgNextAt) < 0) return;
  oledMessageDraw();
  oledMsgDirty = false;
  oledMsgNextAt = now + 500;        // animate caret + drain timer bar
}

// --- web pixel editor -------------------------------------------------------
// The browser sends the 1024-byte canvas as base64. Row-major, 16 bytes/row,
// MSB = leftmost pixel — exactly the layout drawBitmap() expects.
static int oledB64Value(unsigned char c) {
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= 'a' && c <= 'z') return c - 'a' + 26;
  if (c >= '0' && c <= '9') return c - '0' + 52;
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

static bool oledDrawLoad(const String &b64) {
  if (b64.length() < 1364) return false;   // 1024 B -> 1366 chars + '=='
  uint32_t acc = 0;
  int out = 0, bits = 0;
  for (unsigned i = 0; i < b64.length() && out < (int)sizeof(oledDrawBits); i++) {
    unsigned char c = (unsigned char)b64[i];
    if (c == '=' || c == '\r' || c == '\n' || c == ' ') continue;
    int v = oledB64Value(c);
    if (v < 0) return false;
    acc = (acc << 6) | (uint32_t)v;
    bits += 6;
    if (bits >= 8) {
      bits -= 8;
      oledDrawBits[out++] = (uint8_t)((acc >> bits) & 0xFF);
    }
  }
  return out == (int)sizeof(oledDrawBits);
}

void oledDrawShow() {
  if (!displayOk) return;
  display.clearDisplay();
  display.drawBitmap(0, 0, oledDrawBits, DISP_W, DISP_H, SH110X_WHITE);
  display.display();
}

void oledDrawClear() {
  if (dispMode == DM_DRAW) {
    dispMode = DM_ANIM;
    animNextAt = 0;                  // resume animations immediately
  }
}

void displayInit() {
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);
  displayOk = display.begin(0x3C, true);
  if (!displayOk) displayOk = display.begin(0x3D, true);
  if (!displayOk) {
    bootAnimActive = false;
    Serial.println("[OLED] SH1106 not found on 0x3C/0x3D");
    return;
  }
  bootAnimActive = true;
  bootAnimStep   = 0;
  bootAnimNextAt = millis() + BOOT_STEP_MS;
  bootAnimDraw(0);
  Serial.println("[OLED] SH1106 ready - MADE BY SPIDER boot splash");
}

// Draws the current frame, then advances. Scheduling from the END of the
// redraw keeps a slow panel from starving the HID queue / web server.
void animTick(unsigned long now) {
  if (!displayOk) return;
  if (ANIMATION_COUNT <= 0) return;
  if (animIndex < 0) animIndex = 0;
  if (animIndex >= ANIMATION_COUNT) animIndex = ANIMATION_COUNT - 1;
  if ((long)(now - animNextAt) < 0) return;

  const Animation &a = ANIMATIONS[animIndex];
  uint8_t fps = a.fps ? a.fps : 12;
  if (fps > 20) fps = 20;
  if (animFrame < 0 || animFrame >= a.count) animFrame = 0;

  display.clearDisplay();
  display.drawBitmap(0, 0, a.frames[animFrame], DISP_W, DISP_H, SH110X_WHITE);
  display.display();

  animFrame++;
  if (animFrame >= a.count) animFrame = 0;

  // No watermark on animation frames — the bitmap is shown as authored.
  // Branding stays in the one-shot boot splash, web UI and docs.
  // No queue throttle: the HID delay pumps call animTick(), so frames
  // keep advancing while a payload runs.
  animNextAt = millis() + (1000 / fps);
}

#endif
