struct Func0208b0a4Self {
    int f0;
    int f4;
    int f8;
    int f12;
};
extern int NNSi_SndFaderGet(struct Func0208b0a4Self *self);

void NNSi_SndFaderSet(struct Func0208b0a4Self *self, int target, int frames) {
    self->f0 = NNSi_SndFaderGet(self);
    self->f4 = target;
    self->f12 = frames;
    self->f8 = 0;
}
