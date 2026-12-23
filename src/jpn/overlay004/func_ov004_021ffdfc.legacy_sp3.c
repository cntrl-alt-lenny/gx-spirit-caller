#include "ov004_wifi.h"

extern void TP_RequestAutoSamplingStopAsync(void);
extern void TP_WaitBusy(int mask);
extern unsigned int TP_CheckError(unsigned int arg);

void func_ov004_021ffdfc(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(4);
    } while (TP_CheckError(4));
    func_ov004_021ff6cc(&data_ov004_02293a34);
}
