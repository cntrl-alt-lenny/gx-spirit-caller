typedef unsigned short u16;

struct S {
    u16 id;
    u16 side : 1;
    u16 _p2a : 5;
    u16 type : 6;
    u16 _p2b : 4;
    u16 _p4a : 2;
    u16 skip : 1;
    u16 _p4b : 13;
};

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int func_ov002_021c1d64(void *self, int a, int b);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);
extern int Ov002_ResolveDestroyFittingSlots(void *effect, int a);

int Ov002_ResolveBurstStreamOfDestruction(struct S *self, int arg) {
    int i;

    if (self->skip) {
        return 0;
    }
    if (self->type != 0x23) {
        for (i = 0; i <= 4; i++) {
            if (Card_HasSameName(Ov002_GetSlotCardId(self->side, i), 0xfa7) != 0
                && func_ov002_021c1d64(self, self->side, i) != 0) {
                Ov002_QueueAddSlotEffect(self->side, i, self->id, 1, 0);
            }
        }
        Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
    }
    return Ov002_ResolveDestroyFittingSlots(self, arg);
}
