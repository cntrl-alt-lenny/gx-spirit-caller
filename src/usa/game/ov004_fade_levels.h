/* Brightness levels for the Wi-Fi settings screens. */
#ifndef GAME_OV004_FADE_LEVELS_H_
#define GAME_OV004_FADE_LEVELS_H_

#include "game/types.h"

enum {
    UI_FADE_FROM_BLACK,
    UI_FADE_TO_BLACK,
    UI_FADE_FROM_WHITE,
    UI_FADE_TO_WHITE,
    UI_FADE_KINDS
};

/* Brightness by kind of fade. */
typedef struct {
    s8 level[UI_FADE_KINDS];
} UiFadeLevels;

extern const UiFadeLevels gOv004_FadeStartLevels;
extern const UiFadeLevels gOv004_FadeEndLevels;

#endif
