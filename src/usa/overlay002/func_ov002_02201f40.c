struct Self { unsigned short f0; unsigned short side : 1; };
struct State { char pad[0xcec]; int side; char pad2[8]; int mode; };
extern struct State data_ov002_022d008c;
extern char data_ov002_022cf09c[];
extern int func_ov002_021ff1c8(int unused_a, int b);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021c9d10(int arg);
int func_ov002_02201f40(struct Self *self) {
    if (data_ov002_022d008c.side == self->side) return 0;
    if (data_ov002_022d008c.mode != 3) return 0;
    if (func_ov002_021ff1c8((int)self, self->side) < 2) return 0;
    if (*(unsigned int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) < 2) return 0;
    if (func_ov002_021ca1d8(self->side) == 0) return 0;
    return func_ov002_021c9d10(self->side) != 0;
}

