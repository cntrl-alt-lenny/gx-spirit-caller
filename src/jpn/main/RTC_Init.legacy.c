#include "../game/clock_read.h"
#include "../game/pxi_callbacks.h"
#include <nitro/pxi.h>

#define RTC_TAG 5

#include "../game/rtc_state.h"

extern unsigned short gRtcInitDone;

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
