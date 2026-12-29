/* RtcWaitBusy: poll gRtcState (u32) until it's no longer 1.
 * Natural C (`while (*p == 1) {}`) picks r0 for the base pointer;
 * the original uses ip -- a register-choice mismatch, not a real
 * codegen gap, but ships as asm to match exactly.
 */

#include "../game/clock_read.h"
#include "../game/rtc_state.h"

asm void RtcWaitBusy(void) {
    nofralloc
    ldr     ip, =gRtcState
loop_top:
    ldr     r0, [ip, #0x0]
    cmp     r0, #0x1
    beq     loop_top
    bx      lr
}
