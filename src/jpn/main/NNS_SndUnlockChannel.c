extern int data_021a4778;
extern void SND_UnlockChannel(int channels, int z);

void NNS_SndUnlockChannel(int n) {
    if (n == 0) {
        return;
    }
    SND_UnlockChannel(n, 0);
    data_021a4778 &= ~n;
}
