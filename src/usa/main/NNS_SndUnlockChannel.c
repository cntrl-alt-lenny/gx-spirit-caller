extern int gSndLockedChannels;
extern void SND_UnlockChannel(int channels, int z);

void NNS_SndUnlockChannel(int n) {
    if (n == 0) {
        return;
    }
    SND_UnlockChannel(n, 0);
    gSndLockedChannels &= ~n;
}
