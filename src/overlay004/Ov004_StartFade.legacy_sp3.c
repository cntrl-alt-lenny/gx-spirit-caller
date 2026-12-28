#include "ov004_wifi.h"

extern const UiFadeLevels gOv004_FadeStartLevels;

/* Starts to fade layers of a display. */
BOOL Ov004_StartFade(int kind, int display, int layers, int frames) {
    UiFadeLevels starts = gOv004_FadeStartLevels;
    UiFade *fade = display == UI_TOP ? &gOv004_Fades->fades[0] : &gOv004_Fades->fades[1];

    if (fade->running) {
        return FALSE;
    }
    if (display == UI_TOP) {
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, layers, starts.level[kind]);
    } else {
        G2x_SetPlaneBrightness(&REG_BLDCNT, layers, starts.level[kind]);
    }
    fade->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_UpdateFade, fade, 200);
    fade->frame = 0;
    fade->kind = kind;
    fade->frames = frames;
    fade->running = TRUE;
    return TRUE;
}
