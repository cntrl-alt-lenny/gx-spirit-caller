struct Func02087528Self {
    int f0;
    int pad4;
    int f8;
};
extern void SND_SetChannelPan(int channels, int pan);

void NNS_SndWaveOutSetPan(struct Func02087528Self *self, int arg) {
    if (self->f8 == 0) {
        return;
    }
    SND_SetChannelPan(1 << self->f0, arg);
}
