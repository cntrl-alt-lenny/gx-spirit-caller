/* NNS_SndPlayerStopSeq: deref-then-tail-call. tail-call
 * NNSi_SndPlayerStopSeq(*handle, frames); frames stays in r1.
 *
 *     ldr ip, .L_02087f30
 *     ldr r0, [r0, #0x0]
 *     bx  ip
 *  .L_02087f30: .word NNSi_SndPlayerStopSeq
 */

extern void NNSi_SndPlayerStopSeq(void *player, int frames);

void NNS_SndPlayerStopSeq(void **handle, int frames) {
    NNSi_SndPlayerStopSeq(*handle, frames);
}
