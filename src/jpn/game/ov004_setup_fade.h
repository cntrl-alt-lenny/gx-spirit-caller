#ifndef OV004_SETUP_FADE_H
#define OV004_SETUP_FADE_H

/* Fades of the two displays, by the hardware's brightness blending. */

#include "ov004_setup_ui.h"

#define UI_BRIGHTNESS_MAX 16

/* Colour effect: planes that change, and brightness from -16, black, to 16,
 * white. The second leaves the planes as they are. */
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);
extern void Blend_UpdateBrightness(volatile u16 *reg, int brightness);

#include "../game/ov004_fade_levels.h"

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

#endif
