struct Self { unsigned short f0; unsigned short player:1; unsigned short slot:5; unsigned short rest:10; };
extern int func_ov002_021b9af4(int player, int idx);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021bc7e8(int self, int player, int slot);
extern int func_ov002_021ff1c8(int unused_a, int b);
extern int func_ov002_021bc1a8(int player, int slot);
int func_ov002_02209178(struct Self *self) {
    int limit = func_ov002_021b9af4(self->player, self->slot);
    int value;
    if (limit == 0) return 0;
    if (func_ov002_021ca1d8(self->player) == 0) return 0;
    if (func_ov002_021ca310(self->player, 0x1813) == 0) return 0;
    if (func_ov002_021bc7e8(self->player, self->player, self->slot) == 0) return 0;
    value = func_ov002_021ff1c8((int)self, self->player);
    return limit <= value + func_ov002_021bc1a8(self->player, self->slot);
}

