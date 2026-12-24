#include "ov004_wifi.h"

#define STYLUS_START_MASK 2
#define SAMPLES_PER_FRAME 4

extern int TP_GetUserInfo(u16 *out);
extern void TP_SetCalibrateParam(short *calibration);
extern void TP_RequestAutoSamplingStartAsync(u32 line, u32 frequency, void *samples, u32 count);
extern void TP_WaitBusy(int commands);
extern u32 TP_CheckError(u32 commands);

void Ov004_InitInput(void) {
    u16 calibration[6];

    gOv004_Input = Ov004_AllocCleared(sizeof(InputWork), 4);
    if (TP_GetUserInfo(calibration) == 0) {
        func_02093bfc();
    }
    TP_SetCalibrateParam((short *)calibration);
    TP_RequestAutoSamplingStartAsync(0, SAMPLES_PER_FRAME, gOv004_Input->samples, TOUCH_SAMPLES);
    TP_WaitBusy(STYLUS_START_MASK);
    if (TP_CheckError(STYLUS_START_MASK)) {
        func_02093bfc();
    }
    Ov004_ReadInput();
}
