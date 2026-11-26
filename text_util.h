#ifndef TEXT_UTIL_H
#define TEXT_UTIL_H

// Small ASCII helpers used by the USB HID typing paths.
//
// Never call String::toUpperCase()/toLowerCase() on UTF-8 text: toupper() with
// negative char values is undefined, and emoji/CJK bytes are negative chars on
// Xtensa. These helpers only touch a-z and leave every other byte untouched.

#include <Arduino.h>

static inline char asciiUpperChar(char c) {
  return (c >= 'a' && c <= 'z') ? (char)(c - 32) : c;
}

static String asciiUpper(const String &s) {
  String r = s;
  for (unsigned i = 0; i < r.length(); i++) r[i] = asciiUpperChar(r[i]);
  return r;
}

// Length in bytes of the UTF-8 sequence whose lead byte is c.
static inline unsigned utf8SeqLen(uint8_t c) {
  if ((c & 0xE0) == 0xC0) return 2;
  if ((c & 0xF0) == 0xE0) return 3;
  if ((c & 0xF8) == 0xF0) return 4;
  return 1;
}

#endif
