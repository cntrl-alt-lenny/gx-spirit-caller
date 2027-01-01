#include "game/rtc_data.h"
#include "game/clock_read.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

#include "game/rtc_state.h"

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
    while (PXI_IsCallbackReady(PXI_TAG_CLOCK, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(PXI_TAG_CLOCK, RtcCommonCallback);
}
