typedef unsigned short u16;
struct S {
    u16 id;
    u16 side : 1;
    u16 slot : 5;
    u16 rest : 10;
};
extern char data_ov002_022ce288[];
extern int Ov002_ResolveSummonNamedListChoice(struct S *effect, int previous);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int Ov002_ResolveNinjitsuArtOfTransformation(struct S *self, int arg) {
    if (*(int *)(data_ov002_022ce288 + 0x5a8) != 1) {
        return Ov002_ResolveSummonNamedListChoice(self, arg);
    } else {
        unsigned int side = self->side;
        unsigned char slot = (unsigned char)self->slot;
        u16 packed = (u16)((unsigned char)side | (slot << 8));
        Ov002_QueueAddSlotEffect(side, *(int *)(data_ov002_022ce288 + 0x5ac), packed, 0x17, 0);
        return 0;
    }
}

