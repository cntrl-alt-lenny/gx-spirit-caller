typedef unsigned short u16;
struct S02208fc0 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int func_ov002_021bc47c(int x, int i);
int func_ov002_02208ed0(struct S02208fc0 *self) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (func_ov002_021bc47c(1 - self->bit0, i) != 0) return 1;
    }
    return 0;
}
