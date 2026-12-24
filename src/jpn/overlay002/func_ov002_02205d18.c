struct Self {
    unsigned short id;
    unsigned short player : 1;
    unsigned short slot : 5;
    unsigned short rest : 8;
    unsigned short flip : 1;
    unsigned short last : 1;
};
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021bc7e8(int a, int b, int c);
extern int func_ov002_021ff1c8(int unused_a, int b);
extern int func_ov002_021bc1a8(int a, int b);
extern int func_ov002_0223f5dc(struct Self *self);
extern int func_ov002_02253600(void *self, int arg1, int arg2);
extern int data_ov002_022cf09c[];

int func_ov002_02205d18(struct Self *self, int unused1) {
    int other = self->player ^ self->flip;
    if (func_ov002_021ca1d8(other) == 0) return 0;
    if (*(int *)((char *)data_ov002_022cf09c + (self->player & 1) * 0x868) == 0) {
        int value = func_ov002_0223f5dc(self);
        if (func_ov002_02253600((void *)self->player, self->id, value) == 0) return 0;
    }
    if (func_ov002_021b3dec(self->player, 11, 0xfa7) != 0) return 0;
    if (func_ov002_021bc7e8(other, self->player, self->slot) == 0) return 0;
    if (func_ov002_021ff1c8((int)self, other) != 0 ||
        (other == self->player && func_ov002_021bc1a8(self->player, self->slot) != 0)) return 1;
    return 0;
}


