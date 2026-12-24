typedef unsigned short u16;
struct S02227d58 { u16 f0; u16 bit0:1; u16 rest:15; u16 _4; u16 _6; u16 _8; u16 _a; u16 fc; };
extern int func_ov002_0220e428(struct S02227d58 *self);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveCliffTheTrapRemover(struct S02227d58 *self) {
    switch (self->fc) {
    case 1:
        func_ov002_0220e428(self);
        break;
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->bit0, 2, 1);
        break;
    }
    return 0;
}
