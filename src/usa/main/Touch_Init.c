#include "../game/touch.h"

#include <nitro/mi.h>

extern void TP_Init(void);
extern int  TP_GetUserInfo(void *out);
extern void TP_SetCalibrateParam(void *p);
extern void OS_HaltForever(void);    /* called if calibration data is unavailable */

void Touch_Init(void) {
    char calibration[8];

    MIi_CpuClearFast(0, &gTouchState, sizeof(gTouchState));
    TP_Init();
    if (TP_GetUserInfo(calibration) != 0) {
        TP_SetCalibrateParam(calibration);
    } else {
        OS_HaltForever();
    }
}
