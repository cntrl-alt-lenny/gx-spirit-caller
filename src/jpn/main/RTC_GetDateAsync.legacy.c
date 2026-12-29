/* Only one request can be pending at a time. */
#include "../game/clock_read.h"
#include <nitro/os_irq.h>

#include "../game/rtc_state.h"

int RTC_GetDateAsync(void *date, void (*callback)(int result, int arg), int arg) {
    int saved = OS_DisableIrq();
    if (gRtcState.busy != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    gRtcState.busy = 1;
    OS_RestoreIrq(saved);
    gRtcState.command = 0;
    gRtcState.pending = 0;
    gRtcState.out = date;
    gRtcState.callback = callback;
    gRtcState.arg = arg;
    return (RTCi_ReadRawDateAsync() != 0) ? 0 : 3;
}
