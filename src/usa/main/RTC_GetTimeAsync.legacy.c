/* Only one request can be pending at a time: returns 1 then. Else returns 3 when the request cannot
 * be sent, 0 when it was. */

#include "../game/clock_read.h"
#include <nitro/os_irq.h>

#include "../game/rtc_state.h"

int RTC_GetTimeAsync(void *time, void (*callback)(int result, int arg), int arg) {
    int saved = OS_DisableIrq();
    if (gRtcState.busy != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    gRtcState.busy = 1;
    OS_RestoreIrq(saved);
    gRtcState.command = 1;
    gRtcState.pending = 0;
    gRtcState.out = time;
    gRtcState.callback = callback;
    gRtcState.arg = arg;
    int result = RTCi_ReadRawTimeAsync();
    return (result != 0) ? 0 : 3;
}
