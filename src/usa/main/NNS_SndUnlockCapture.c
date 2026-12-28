extern unsigned int gSndLockedCaptureMask;

void NNS_SndUnlockCapture(unsigned int mask) {
    gSndLockedCaptureMask &= ~mask;
}
