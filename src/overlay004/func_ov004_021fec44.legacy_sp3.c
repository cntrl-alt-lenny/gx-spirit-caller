#include "ov004_wifi.h"

#define FADE_TASK_PRIORITY 200

extern const UiFadeLevels data_ov004_02209a40;      /* brightness at the start */

/* Starts to fade layers of a display. */
BOOL func_ov004_021fec44(int kind, int display, int layers, int frames) {
    UiFadeLevels starts = data_ov004_02209a40;
    UiFade *fade = display == 1 ? &data_ov004_02293c80->fades[0] : &data_ov004_02293c80->fades[1];

    if (fade->running) {
        return FALSE;
    }
    if (display == 1) {
        func_0208e2f4(UI_REG_BLDCNT_SUB, layers, starts.level[kind]);
    } else {
        func_0208e2f4(UI_REG_BLDCNT, layers, starts.level[kind]);
    }
    fade->task = func_ov004_02200b60(1, func_ov004_021feb0c, fade, FADE_TASK_PRIORITY);
    fade->frame = 0;
    fade->kind = kind;
    fade->frames = frames;
    fade->running = TRUE;
    return TRUE;
}
