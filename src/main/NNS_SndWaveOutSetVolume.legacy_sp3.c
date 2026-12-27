struct Func02087558Self {
    int f0;
    int pad4;
    int f8;
};
extern void SND_SetChannelVolume(int channels, int volume, int z);

void NNS_SndWaveOutSetVolume(struct Func02087558Self *self, int arg) {
    if (self->f8 == 0) {
        return;
    }
    SND_SetChannelVolume(1 << self->f0, arg, 0);
}
