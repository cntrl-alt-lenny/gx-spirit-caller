struct SndSeqPlayer;
extern void ShutdownPlayer(struct SndSeqPlayer *player);

void NNSi_SndPlayerFreeSeqPlayer(void *p) {
    ShutdownPlayer(p);
}
