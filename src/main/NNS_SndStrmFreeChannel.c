struct F02088518 {
    char pad[68];
    int f44;
    int f48;
};
extern void NNS_SndUnlockChannel(int x);

void NNS_SndStrmFreeChannel(struct F02088518 *self) {
    if (self->f44 == 0) {
        return;
    }
    NNS_SndUnlockChannel(self->f44);
    self->f44 = 0;
    self->f48 = 0;
}
