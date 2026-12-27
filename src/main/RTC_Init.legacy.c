#include <nitro/pxi.h>

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    char pad10[0x1c - 0x10];
    int f1c;
} State;

extern unsigned short data_021a8434;
extern State data_021a8438;
extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern void RtcCommonCallback(int unused, unsigned int message, int error);

void RTC_Init(void) {
    if (data_021a8434 != 0) {
        return;
    }
    data_021a8434 = 1;
    data_021a8438.f0 = 0;
    data_021a8438.f4 = 0;
    data_021a8438.f1c = 0;
    data_021a8438.f8 = 0;
    data_021a8438.fc = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
