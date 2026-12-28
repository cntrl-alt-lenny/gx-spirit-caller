struct SndArcStrmPlayer {
    char _pad_000[0x110];
    volatile int f110;
    char _pad_114[0x14c - 0x110 - 4];
    int *f14c;
};

void FreePlayer(struct SndArcStrmPlayer *self) {
    if (self->f14c != 0) {
        *self->f14c = 0;
        self->f14c = 0;
    }
    self->f110 &= ~1;
    self->f110 &= ~4;
    self->f110 &= ~2;
}
