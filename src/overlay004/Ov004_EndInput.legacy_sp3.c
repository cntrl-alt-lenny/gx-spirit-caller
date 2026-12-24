#include "ov004_wifi.h"

#define STYLUS_STOP_MASK 4

extern void TP_RequestAutoSamplingStopAsync(void);
extern void TP_WaitBusy(int commands);
extern u32 TP_CheckError(u32 commands);

void Ov004_EndInput(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(STYLUS_STOP_MASK);
    } while (TP_CheckError(STYLUS_STOP_MASK));
    Ov004_FreeAndClear(&gOv004_Input);
}
