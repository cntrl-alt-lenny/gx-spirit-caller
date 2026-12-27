extern int data_021a4778;
extern void SND_LockChannel(int channels, int b);

int NNS_SndLockChannel(int mask) {
    if (mask == 0) {
        return 1;
    }
    if (mask & data_021a4778) {
        return 0;
    }
    SND_LockChannel(mask, 0);
    data_021a4778 |= mask;
    return 1;
}
