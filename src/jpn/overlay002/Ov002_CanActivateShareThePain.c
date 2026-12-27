typedef unsigned short u16;

struct Self { u16 f0; u16 b0 : 1; u16 : 5; u16 kind : 6; };

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);

int Ov002_CanActivateShareThePain(struct Self *self) {
    if (self->kind != 0x23) {
        if (Ov002_CountTributableMonstersExcept(self->b0, -1) == 0)
            return 0;
    }
    if (Ov002_CountTributableMonstersExcept(1 - self->b0, -1) == 0)
        return 0;
    return 1;
}
