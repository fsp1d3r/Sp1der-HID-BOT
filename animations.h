// AUTO-GENERATED animation registry (built from the *_frame_NNN symbols).
#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <Arduino.h>
#include "Shock.h"
#include "Smirking.h"
#include "Snow.h"
#include "Winking_h.h"
#include "piano.h"
#include "sad_1.h"
#include "scan_wifi.h"
#include "sleep_h.h"
#include "weight_lifting.h"
#include "zoom.h"

struct Animation {
  const char *name;
  const unsigned char *const *frames;
  uint16_t count;
  uint8_t  fps;
};

static const unsigned char *const Shock_frames[] PROGMEM = {
  Shock_frame_001, Shock_frame_002, Shock_frame_003, Shock_frame_004, Shock_frame_005, Shock_frame_006, Shock_frame_007, Shock_frame_008,
  Shock_frame_009, Shock_frame_010, Shock_frame_011, Shock_frame_012, Shock_frame_013, Shock_frame_014, Shock_frame_015, Shock_frame_016,
  Shock_frame_017, Shock_frame_018, Shock_frame_019, Shock_frame_020, Shock_frame_021, Shock_frame_022, Shock_frame_023, Shock_frame_024,
  Shock_frame_025, Shock_frame_026, Shock_frame_027, Shock_frame_028, Shock_frame_029, Shock_frame_030, Shock_frame_031, Shock_frame_032,
  Shock_frame_033, Shock_frame_034, Shock_frame_035, Shock_frame_036, Shock_frame_037, Shock_frame_038, Shock_frame_039, Shock_frame_040,
  Shock_frame_041, Shock_frame_042, Shock_frame_043, Shock_frame_044, Shock_frame_045, Shock_frame_046, Shock_frame_047, Shock_frame_048,
  Shock_frame_049, Shock_frame_050,
};

static const unsigned char *const Smirking_frames[] PROGMEM = {
  Smirking_frame_001, Smirking_frame_002, Smirking_frame_003, Smirking_frame_004, Smirking_frame_005, Smirking_frame_006, Smirking_frame_007, Smirking_frame_008,
  Smirking_frame_009, Smirking_frame_010, Smirking_frame_011, Smirking_frame_012, Smirking_frame_013, Smirking_frame_014, Smirking_frame_015, Smirking_frame_016,
  Smirking_frame_017, Smirking_frame_018, Smirking_frame_019, Smirking_frame_020, Smirking_frame_021, Smirking_frame_022, Smirking_frame_023, Smirking_frame_024,
  Smirking_frame_025, Smirking_frame_026, Smirking_frame_027, Smirking_frame_028, Smirking_frame_029, Smirking_frame_030, Smirking_frame_031, Smirking_frame_032,
  Smirking_frame_033, Smirking_frame_034, Smirking_frame_035, Smirking_frame_036, Smirking_frame_037, Smirking_frame_038, Smirking_frame_039, Smirking_frame_040,
  Smirking_frame_041, Smirking_frame_042, Smirking_frame_043, Smirking_frame_044, Smirking_frame_045, Smirking_frame_046, Smirking_frame_047, Smirking_frame_048,
  Smirking_frame_049, Smirking_frame_050,
};

static const unsigned char *const Snow_frames[] PROGMEM = {
  Snow_frame_001, Snow_frame_002, Snow_frame_003, Snow_frame_004, Snow_frame_005, Snow_frame_006, Snow_frame_007, Snow_frame_008,
  Snow_frame_009, Snow_frame_010, Snow_frame_011, Snow_frame_012, Snow_frame_013, Snow_frame_014, Snow_frame_015, Snow_frame_016,
  Snow_frame_017, Snow_frame_018, Snow_frame_019, Snow_frame_020, Snow_frame_021, Snow_frame_022, Snow_frame_023, Snow_frame_024,
  Snow_frame_025, Snow_frame_026, Snow_frame_027, Snow_frame_028, Snow_frame_029, Snow_frame_030, Snow_frame_031, Snow_frame_032,
  Snow_frame_033, Snow_frame_034, Snow_frame_035, Snow_frame_036, Snow_frame_037, Snow_frame_038, Snow_frame_039, Snow_frame_040,
  Snow_frame_041, Snow_frame_042, Snow_frame_043, Snow_frame_044, Snow_frame_045, Snow_frame_046, Snow_frame_047, Snow_frame_048,
  Snow_frame_049, Snow_frame_050,
};

static const unsigned char *const Winking_h_frames[] PROGMEM = {
  Winking_h_frame_001, Winking_h_frame_002, Winking_h_frame_003, Winking_h_frame_004, Winking_h_frame_005, Winking_h_frame_006,
};

static const unsigned char *const piano_frames[] PROGMEM = {
  piano_frame_001, piano_frame_002, piano_frame_003, piano_frame_004, piano_frame_005, piano_frame_006, piano_frame_007, piano_frame_008,
  piano_frame_009, piano_frame_010, piano_frame_011, piano_frame_012, piano_frame_013, piano_frame_014, piano_frame_015, piano_frame_016,
  piano_frame_017, piano_frame_018, piano_frame_019, piano_frame_020, piano_frame_021, piano_frame_022, piano_frame_023, piano_frame_024,
  piano_frame_025, piano_frame_026, piano_frame_027, piano_frame_028, piano_frame_029, piano_frame_030, piano_frame_031, piano_frame_032,
  piano_frame_033, piano_frame_034, piano_frame_035, piano_frame_036, piano_frame_037, piano_frame_038, piano_frame_039, piano_frame_040,
  piano_frame_041,
};

static const unsigned char *const sad_1_frames[] PROGMEM = {
  sad_1_frame_001, sad_1_frame_002, sad_1_frame_003, sad_1_frame_004, sad_1_frame_005, sad_1_frame_006, sad_1_frame_007, sad_1_frame_008,
  sad_1_frame_009, sad_1_frame_010, sad_1_frame_011, sad_1_frame_012, sad_1_frame_013, sad_1_frame_014, sad_1_frame_015, sad_1_frame_016,
  sad_1_frame_017, sad_1_frame_018, sad_1_frame_019, sad_1_frame_020, sad_1_frame_021, sad_1_frame_022, sad_1_frame_023, sad_1_frame_024,
  sad_1_frame_025, sad_1_frame_026, sad_1_frame_027, sad_1_frame_028, sad_1_frame_029, sad_1_frame_030, sad_1_frame_031, sad_1_frame_032,
  sad_1_frame_033, sad_1_frame_034, sad_1_frame_035, sad_1_frame_036, sad_1_frame_037, sad_1_frame_038, sad_1_frame_039, sad_1_frame_040,
  sad_1_frame_041, sad_1_frame_042, sad_1_frame_043, sad_1_frame_044, sad_1_frame_045, sad_1_frame_046, sad_1_frame_047, sad_1_frame_048,
  sad_1_frame_049, sad_1_frame_050,
};

static const unsigned char *const scan_wifi_frames[] PROGMEM = {
  scan_wifi_frame_001, scan_wifi_frame_002, scan_wifi_frame_003, scan_wifi_frame_004, scan_wifi_frame_005, scan_wifi_frame_006, scan_wifi_frame_007, scan_wifi_frame_008,
  scan_wifi_frame_009, scan_wifi_frame_010, scan_wifi_frame_011, scan_wifi_frame_012, scan_wifi_frame_013, scan_wifi_frame_014, scan_wifi_frame_015, scan_wifi_frame_016,
  scan_wifi_frame_017, scan_wifi_frame_018, scan_wifi_frame_019, scan_wifi_frame_020, scan_wifi_frame_021, scan_wifi_frame_022, scan_wifi_frame_023, scan_wifi_frame_024,
  scan_wifi_frame_025, scan_wifi_frame_026, scan_wifi_frame_027, scan_wifi_frame_028, scan_wifi_frame_029, scan_wifi_frame_030, scan_wifi_frame_031, scan_wifi_frame_032,
  scan_wifi_frame_033, scan_wifi_frame_034, scan_wifi_frame_035, scan_wifi_frame_036, scan_wifi_frame_037, scan_wifi_frame_038, scan_wifi_frame_039, scan_wifi_frame_040,
  scan_wifi_frame_041, scan_wifi_frame_042, scan_wifi_frame_043, scan_wifi_frame_044, scan_wifi_frame_045, scan_wifi_frame_046, scan_wifi_frame_047, scan_wifi_frame_048,
  scan_wifi_frame_049, scan_wifi_frame_050,
};

static const unsigned char *const sleep_h_frames[] PROGMEM = {
  sleep_h_frame_001, sleep_h_frame_002, sleep_h_frame_003, sleep_h_frame_004, sleep_h_frame_005, sleep_h_frame_006, sleep_h_frame_007, sleep_h_frame_008,
  sleep_h_frame_009, sleep_h_frame_010, sleep_h_frame_011, sleep_h_frame_012, sleep_h_frame_013, sleep_h_frame_014, sleep_h_frame_015, sleep_h_frame_016,
  sleep_h_frame_017, sleep_h_frame_018, sleep_h_frame_019, sleep_h_frame_020, sleep_h_frame_021, sleep_h_frame_022, sleep_h_frame_023, sleep_h_frame_024,
  sleep_h_frame_025, sleep_h_frame_026, sleep_h_frame_027, sleep_h_frame_028, sleep_h_frame_029, sleep_h_frame_030, sleep_h_frame_031, sleep_h_frame_032,
  sleep_h_frame_033, sleep_h_frame_034, sleep_h_frame_035, sleep_h_frame_036, sleep_h_frame_037, sleep_h_frame_038, sleep_h_frame_039, sleep_h_frame_040,
  sleep_h_frame_041, sleep_h_frame_042, sleep_h_frame_043, sleep_h_frame_044, sleep_h_frame_045, sleep_h_frame_046, sleep_h_frame_047, sleep_h_frame_048,
  sleep_h_frame_049, sleep_h_frame_050,
};

static const unsigned char *const weight_lifting_frames[] PROGMEM = {
  weight_lifting_frame_001, weight_lifting_frame_002, weight_lifting_frame_003, weight_lifting_frame_004, weight_lifting_frame_005, weight_lifting_frame_006, weight_lifting_frame_007, weight_lifting_frame_008,
  weight_lifting_frame_009, weight_lifting_frame_010, weight_lifting_frame_011, weight_lifting_frame_012, weight_lifting_frame_013, weight_lifting_frame_014, weight_lifting_frame_015, weight_lifting_frame_016,
  weight_lifting_frame_017, weight_lifting_frame_018, weight_lifting_frame_019, weight_lifting_frame_020, weight_lifting_frame_021, weight_lifting_frame_022, weight_lifting_frame_023, weight_lifting_frame_024,
  weight_lifting_frame_025, weight_lifting_frame_026, weight_lifting_frame_027, weight_lifting_frame_028, weight_lifting_frame_029, weight_lifting_frame_030, weight_lifting_frame_031, weight_lifting_frame_032,
  weight_lifting_frame_033, weight_lifting_frame_034, weight_lifting_frame_035, weight_lifting_frame_036, weight_lifting_frame_037, weight_lifting_frame_038, weight_lifting_frame_039, weight_lifting_frame_040,
  weight_lifting_frame_041, weight_lifting_frame_042, weight_lifting_frame_043, weight_lifting_frame_044, weight_lifting_frame_045, weight_lifting_frame_046, weight_lifting_frame_047, weight_lifting_frame_048,
  weight_lifting_frame_049, weight_lifting_frame_050,
};

static const unsigned char *const zoom_frames[] PROGMEM = {
  zoom_frame_001, zoom_frame_002, zoom_frame_003, zoom_frame_004, zoom_frame_005, zoom_frame_006, zoom_frame_007, zoom_frame_008,
  zoom_frame_009, zoom_frame_010, zoom_frame_011, zoom_frame_012, zoom_frame_013, zoom_frame_014, zoom_frame_015, zoom_frame_016,
  zoom_frame_017, zoom_frame_018, zoom_frame_019, zoom_frame_020, zoom_frame_021, zoom_frame_022, zoom_frame_023, zoom_frame_024,
  zoom_frame_025, zoom_frame_026, zoom_frame_027, zoom_frame_028, zoom_frame_029, zoom_frame_030, zoom_frame_031, zoom_frame_032,
  zoom_frame_033, zoom_frame_034, zoom_frame_035, zoom_frame_036, zoom_frame_037, zoom_frame_038, zoom_frame_039, zoom_frame_040,
  zoom_frame_041, zoom_frame_042, zoom_frame_043, zoom_frame_044, zoom_frame_045, zoom_frame_046, zoom_frame_047, zoom_frame_048,
  zoom_frame_049, zoom_frame_050,
};

static const Animation ANIMATIONS[] = {
  {"Shock", Shock_frames, 50, 12},
  {"Smirking", Smirking_frames, 50, 12},
  {"Snow", Snow_frames, 50, 10},
  {"Wink", Winking_h_frames, 6, 10},
  {"Piano", piano_frames, 41, 15},
  {"Sad", sad_1_frames, 50, 10},
  {"Cyber Scan", scan_wifi_frames, 50, 12},
  {"Sleep 2", sleep_h_frames, 50, 8},
  {"Weight Lift", weight_lifting_frames, 50, 12},
  {"Zoom", zoom_frames, 50, 15},
};
static const int ANIMATION_COUNT = sizeof(ANIMATIONS) / sizeof(ANIMATIONS[0]);

#endif
