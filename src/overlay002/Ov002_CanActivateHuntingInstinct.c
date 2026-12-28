struct Ov002Effect;
extern int Ov002_CanActivateSummonFromHandList(void *effect, void *context);

struct F0220d7c0_Self {
    unsigned short pad0;
    unsigned short a : 1;
    unsigned short b : 5;
    unsigned short type : 6;
    unsigned short c : 4;
    unsigned char pad4[0x10];
    unsigned int w0 : 9;
    unsigned int bit : 1;
};

int Ov002_CanActivateHuntingInstinct(struct F0220d7c0_Self *self, struct Ov002Effect *arg) {
    if (self->type == 8) {
        if (self->bit == self->a) return 0;
        return Ov002_CanActivateSummonFromHandList(self, arg);
    }
    return 0;
}
