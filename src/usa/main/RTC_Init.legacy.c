#include <nitro/pxi.h>

#define RTC_TAG 5

typedef struct {
    int busy;
    void (*callback)(int result, int arg);
    void *out;
    void *out2;
    int arg;
    unsigned int command;
    int pending;
    void (*alarm)(void);
} RtcState;

extern unsigned short gRtcInitDone;
extern RtcState gRtcState;
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void RtcCommonCallback(int unused, unsigned int message, int error);

void RTC_Init(void) {
    if (gRtcInitDone != 0) {
        return;
    }
    gRtcInitDone = 1;
    gRtcState.busy = 0;
    gRtcState.callback = 0;
    gRtcState.alarm = 0;
    gRtcState.out = 0;
    gRtcState.out2 = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(RTC_TAG, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(RTC_TAG, RtcCommonCallback);
}
