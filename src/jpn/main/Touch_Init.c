#include "../game/touch.h"

#include <nitro/mi.h>

extern void TP_Init(void);
#include "../game/touch_calibration.h"
extern void OS_HaltForever(void);    /* called if calibration data is unavailable */

void Touch_Init(void) {
    TouchCalibration calibration;

    MIi_CpuClearFast(0, &gTouchState, sizeof(gTouchState));
    TP_Init();
    if (TP_GetUserInfo(&calibration) != 0) {
        TP_SetCalibrateParam(&calibration);
    } else {
        OS_HaltForever();
    }
}
