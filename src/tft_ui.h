#pragma once
#include <stdint.h>

// Display driver assumes 320x240 landscape ILI9341 on SPI.
// Change pins in tft_ui.cpp if required by your wiring.

static constexpr int TFT_MAX_OPTIONS = 12;   // most settings one menu can hold

// Where the knob is (same values as MenuLevel in main.cpp).
enum TftUiLevel {
  TFT_LEVEL_MENU,     // menu name highlighted: turn = next menu, click = open
  TFT_LEVEL_OPTION,   // inside a menu: turn = next setting, click = edit
  TFT_LEVEL_EDIT,     // editing a setting: turn = change value, click = done
};

struct TftUiState {
  int         level;                 // TftUiLevel
  int         menuIndex, menuCount;
  const char *menuName;
  int         optionIndex;           // == optionCount means the "Back" row
  int         optionCount;
  const char *optionNames[TFT_MAX_OPTIONS];
  char        optionValues[TFT_MAX_OPTIONS][24];
  int         activeVoices, maxVoices;
  int         recordingState;        // 0 stopped, 1 recording, 2 playing, 3 paused
  bool        hasRecording;
  int         liveMode;              // desktop chord tab: 0 off, 1 auto chords, 2 identify
  bool        showEnvelope;          // Envelope menu: draw the ADSR curve beside its settings,
                                     // which must be in A, D, S, R order
  int         attackMs, decayMs, sustainPct, releaseMs;
};

void tftUiInit();
void tftUiDraw(const TftUiState &state);
