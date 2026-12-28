/* Snd_StopCaptureMode2: stmfd-only + 2-field global check + helper.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [pool]; ldr r1, [r0, #0]
 *     cmp r1, #0; addeq sp; ldmeqia    ; if data.f0 == 0 return
 *     ldr r0, [r0, #4]
 *     cmp r0, #2; addne sp; ldmneia    ; if data.f4 != 2 return
 *     bl NNSi_SndCaptureStop
 *     pop
 */
#include <nnsys/snd.h>

struct F02088e6c {
    void *f0;
    int f4;
};

extern struct F02088e6c gNNSi_SndCaptureState;

void Snd_StopCaptureMode2(void) {
    if (gNNSi_SndCaptureState.f0 == 0) return;
    if (gNNSi_SndCaptureState.f4 != 2) return;
    NNSi_SndCaptureStop();
}
