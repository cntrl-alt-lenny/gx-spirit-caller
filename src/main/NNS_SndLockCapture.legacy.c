extern int gSndLockedCaptureMask;

int NNS_SndLockCapture(int a0) {
    if (a0 & gSndLockedCaptureMask) {
        return 0;
    }
    gSndLockedCaptureMask |= a0;
    return 1;
}
