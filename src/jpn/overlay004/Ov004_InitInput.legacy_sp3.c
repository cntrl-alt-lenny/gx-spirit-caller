#include "ov004_wifi.h"

#define STYLUS_START_MASK 2
#define SAMPLES_PER_FRAME 4

#include "../game/touch_calibration.h"
extern void TP_RequestAutoSamplingStartAsync(u32 line, u32 frequency, void *entries, u32 count);
extern void TP_WaitBusy(int mask);
extern u32 TP_CheckError(u32 mask);

void Ov004_InitInput(void) {
    TouchCalibration calibration;

    gOv004_Input = Ov004_AllocCleared(sizeof(InputWork), 4);
    if (TP_GetUserInfo(&calibration) == 0) {
        OS_HaltForever();
    }
    TP_SetCalibrateParam(&calibration);
    TP_RequestAutoSamplingStartAsync(0, SAMPLES_PER_FRAME, gOv004_Input->samples, TOUCH_SAMPLES);
    TP_WaitBusy(STYLUS_START_MASK);
    if (TP_CheckError(STYLUS_START_MASK)) {
        OS_HaltForever();
    }
    Ov004_ReadInput();
}
