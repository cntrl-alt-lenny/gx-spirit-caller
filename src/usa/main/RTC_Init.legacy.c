#include <nitro/pxi.h>

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    char pad10[0x1c - 0x10];
    int f1c;
} State;

extern unsigned short gRtcInitDone;
extern State gRtcState;
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void RtcCommonCallback(int unused, unsigned int message, int error);

void RTC_Init(void) {
    if (gRtcInitDone != 0) {
        return;
    }
    gRtcInitDone = 1;
    gRtcState.f0 = 0;
    gRtcState.f4 = 0;
    gRtcState.f1c = 0;
    gRtcState.f8 = 0;
    gRtcState.fc = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
