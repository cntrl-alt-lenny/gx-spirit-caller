#include "../game/touch.h"

#include <nitro/mi.h>

extern void TP_Init(void);
extern int  TP_GetUserInfo(void *out);
extern void TP_SetCalibrateParam(void *p);
extern void func_02093b08(void);    /* called if calibration data is unavailable */

void Touch_Init(void) {
    char calibration[8];

    MIi_CpuClearFast(0, &data_02103c94, sizeof(data_02103c94));
    TP_Init();
    if (TP_GetUserInfo(calibration) != 0) {
        TP_SetCalibrateParam(calibration);
    } else {
        func_02093b08();
    }
}
