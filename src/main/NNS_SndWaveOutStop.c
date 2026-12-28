struct Func0208758cSelf {
    int f0;
    int pad4;
    int f8;
};
extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int d);

void NNS_SndWaveOutStop(struct Func0208758cSelf *self) {
    if (self->f8 == 0) {
        return;
    }
    SND_StopTimer(1 << self->f0, 0, 0, 0);
    self->f8 = 0;
}
