#include "../game/clock_read.h"
#include "../game/rtc_state.h"


/* RtcCommonCallback calls it with the result of a request to the clock (0 is success) and the
 * request's argument. */
void RtcGetResultCallback(int result, int unused) {
    gRtcState.result = result;
}
