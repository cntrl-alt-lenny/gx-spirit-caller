#include "ov004_wifi.h"

/* Keeps the top display "fading" for some frames without changing it, so that Ov004_IsFadeOrDelayRunning can be
 * waited for. Returns FALSE if it is fading already. */
BOOL Ov004_StartDelay(int frames) {
    UiFades *work = gOv004_Fades;

    if (work->fades[0].running) {
        return FALSE;
    }
    work->fades[0].task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_UpdateDelay, work, 200);
    work->fades[0].frame = 0;
    work->fades[0].frames = frames;
    work->fades[0].running = TRUE;
    return TRUE;
}
