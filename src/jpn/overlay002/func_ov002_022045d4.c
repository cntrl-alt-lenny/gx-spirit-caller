typedef unsigned short u16;
struct S022046c4 { u16 id; u16 lo : 6; u16 k : 6; u16 t : 2; u16 hi : 2; };

extern int func_ov002_0220463c(struct S022046c4 *self, int b);
extern int func_ov002_02204c88(struct S022046c4 *self, int b);

int func_ov002_022045d4(struct S022046c4 *self, int b) {
    if (self->t == 1 && self->k == 5) {
        return 2;
    }
    switch (self->id) {
    case 0x1506:
        return func_ov002_0220463c(self, b);
    case 0x1694:
        return func_ov002_02204c88(self, b);
    default:
        return 1;
    }
}
