#include <nitro/pxi.h>

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    char pad10[0x1c - 0x10];
    int f1c;
} State;

extern unsigned short data_021a8354;
extern State data_021a8358;
extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern void RtcCommonCallback(int unused, unsigned int message, int error);

void RTC_Init(void) {
    if (data_021a8354 != 0) {
        return;
    }
    data_021a8354 = 1;
    data_021a8358.f0 = 0;
    data_021a8358.f4 = 0;
    data_021a8358.f1c = 0;
    data_021a8358.f8 = 0;
    data_021a8358.fc = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
