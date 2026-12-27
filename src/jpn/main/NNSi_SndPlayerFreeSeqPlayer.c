extern void ShutdownPlayer(void *player);

void NNSi_SndPlayerFreeSeqPlayer(void *p) {
    ShutdownPlayer(p);
}
