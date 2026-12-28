typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Ov002Obj {
    u16 f0;
    u16 flag : 1;
    u16 pad : 5;
    u16 kind : 6;
    u16 rest : 4;
    u32 pad4[4];
    u32 w14_lo : 9;
    u32 w14_bit : 1;
} Ov002Obj;

struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateOnOpposingSummonWithSpace(Ov002Obj *self, struct Ov002Effect *a) {
    if ((u16)(self->kind + 0xfffa) <= 1) {
        if (self->w14_bit == self->flag)
            return 0;
        return Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, a);
    }
    return 0;
}
