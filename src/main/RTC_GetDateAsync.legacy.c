/* Only one request can be pending at a time. */
#include "game/clock_read.h"
#include <nitro/os_irq.h>

#include "game/rtc_state.h"

int RTC_GetDateAsync(void *date, void (*callback)(int result, int arg), int arg) {
    int saved = OS_DisableIrq();
    if (gRtcState.busy != 0) {
        OS_RestoreIrq(saved);
        return RTC_RESULT_BUSY;
    }
    gRtcState.busy = 1;
    OS_RestoreIrq(saved);
    gRtcState.command = RTC_REQUEST_DATE;
    gRtcState.pending = 0;
    gRtcState.out = date;
    gRtcState.callback = callback;
    gRtcState.arg = arg;
    return (RTCi_ReadRawDateAsync() != 0) ? RTC_RESULT_OK : RTC_RESULT_SEND_FAILED;
}
