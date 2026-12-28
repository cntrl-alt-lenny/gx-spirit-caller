#ifndef OV004_SETUP_FADE_H
#define OV004_SETUP_FADE_H

/* Fades of the two displays, by the hardware's brightness blending. */

#include "ov004_setup_ui.h"

#define UI_BRIGHTNESS_MAX 16

/* Colour effect: planes that change, and brightness from -16, black, to 16,
 * white. The second leaves the planes as they are. */
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);
extern void Blend_UpdateBrightness(volatile u16 *reg, int brightness);

enum {
    UI_FADE_FROM_BLACK,
    UI_FADE_TO_BLACK,
    UI_FADE_FROM_WHITE,
    UI_FADE_TO_WHITE,
    UI_FADE_KINDS
};

typedef struct {
    UiTask *task;
    short frame;
    u16 frames;
    u8 kind;
    u8 running;
} UiFade;

/* The top display's fade and the bottom display's. */
typedef struct {
    UiFade fades[2];
} UiFades;

extern UiFades *gOv004_Fades;

/* Brightness by kind of fade. */
typedef struct {
    s8 level[UI_FADE_KINDS];
} UiFadeLevels;

#endif
