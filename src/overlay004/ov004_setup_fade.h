#ifndef OV004_SETUP_FADE_H
#define OV004_SETUP_FADE_H

/* Fades of the two displays, by the hardware's brightness blending. */

#include "ov004_setup_ui.h"

#define UI_REG_BLDCNT ((volatile u16 *)0x04000050)
#define UI_REG_BLDCNT_SUB ((volatile u16 *)0x04001050)

#define UI_BRIGHTNESS_MAX 16

/* Colour effect: planes that change, and brightness from -16, black, to 16,
 * white. The second leaves the planes as they are. */
extern void func_0208e2f4(volatile u16 *reg, int planes, int brightness);
extern void func_0208e254(volatile u16 *reg, int brightness);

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
extern UiFade *data_ov004_02293c80;

/* Brightness by kind of fade. */
typedef struct {
    s8 level[UI_FADE_KINDS];
} UiFadeLevels;

/* Fades layers of a display (1 top, 0 bottom); FALSE if it is fading already. */
extern BOOL func_ov004_021fec44(int kind, int display, int layers, int frames);
/* The task that does it; its argument is the fade. */
extern void func_ov004_021feb0c(UiTask *task, void *arg);

#endif
