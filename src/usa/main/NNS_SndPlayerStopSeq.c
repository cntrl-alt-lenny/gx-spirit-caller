/* NNS_SndPlayerStopSeq: deref-then-tail-call. tail-call
 * NNSi_SndPlayerStopSeq(*handle, frames); frames stays in r1.
 */

extern void NNSi_SndPlayerStopSeq(void *player, int frames);

void NNS_SndPlayerStopSeq(void **handle, int frames) {
    NNSi_SndPlayerStopSeq(*handle, frames);
}
