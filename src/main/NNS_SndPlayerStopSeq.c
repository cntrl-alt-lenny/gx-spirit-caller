extern void NNSi_SndPlayerStopSeq(void *player, int frames);

void NNS_SndPlayerStopSeq(void **handle, int frames) {
    NNSi_SndPlayerStopSeq(*handle, frames);
}
