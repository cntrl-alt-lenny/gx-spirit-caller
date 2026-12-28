struct SndSeqPlayer;
extern void NNSi_SndPlayerStopSeq(struct SndSeqPlayer *player, int frames);

void NNS_SndPlayerStopSeq(void **handle, int frames) {
    NNSi_SndPlayerStopSeq(*handle, frames);
}
