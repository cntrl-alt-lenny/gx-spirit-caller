struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short mid : 14; unsigned short b15 : 1; };
struct Player { int value; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_022576d8(int arg0);
extern int func_ov002_0228c864(int arg0, unsigned int mask, int (*callback)(int, int));
extern int func_ov002_021c848c(int a, int b);
extern int func_ov002_0228db8c(int player, int idx);

int func_ov002_02286ed4(struct Self *self) {
    int mask;
    int result;
    self->b15 = 1;
    mask = func_ov002_022576d8((int)self);
    result = func_ov002_0228c864(1 - self->b0, mask, func_ov002_0228db8c);
    self->b15 = 0;
    if (result >= 0) {
        int value = func_ov002_021c848c(1 - self->b0, result);
        if (data_ov002_022cf16c[(1 - self->b0) & 1].value <= value)
            return 1;
    }
    return 0;
}
