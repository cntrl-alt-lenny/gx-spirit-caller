/* func_ov002_02205c30: for a high f2-field5 lacking Ov002_SlotHasEffect(0x15D3), return 2;
 * else forward to 022058e8. */
struct Func02205d20F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};
struct Func02205d20Self {
    unsigned short pad0;
    struct Func02205d20F2 f2;
};
extern int Ov002_SlotHasEffect(unsigned int bit, unsigned int field5, int code);
extern int func_ov002_022058e8(struct Func02205d20Self *self, int arg1);

int func_ov002_02205c30(struct Func02205d20Self *self, int arg1) {
    if (self->f2.field5 >= 5
        && Ov002_SlotHasEffect(self->f2.bit0, self->f2.field5, 0x15D3) == 0)
        return 2;
    return func_ov002_022058e8(self, arg1);
}
