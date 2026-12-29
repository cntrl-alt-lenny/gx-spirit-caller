#include "../game/clock_read.h"
#include <nitro/rtc.h>
#include "../game/rtc_state.h"

int RTC_GetTime(void *time) {
    int result = RTC_GetTimeAsync(time, RtcGetResultCallback, 0);

    gRtcState.result = result;
    if (result == 0) {
        RtcWaitBusy();
    }
    return gRtcState.result;
}
