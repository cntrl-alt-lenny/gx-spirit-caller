extern int gSndLockedChannels;
extern void SND_LockChannel(int channels, int b);

int NNS_SndLockChannel(int mask) {
    if (mask == 0) {
        return 1;
    }
    if (mask & gSndLockedChannels) {
        return 0;
    }
    SND_LockChannel(mask, 0);
    gSndLockedChannels |= mask;
    return 1;
}
