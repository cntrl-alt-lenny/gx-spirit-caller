typedef unsigned short u16;
struct S022298b8 { u16 f0; u16 bit0:1; u16 rest:15; u16 _4; u16 _6; u16 _8; u16 _a; u16 fc; };
extern int func_ov002_0223154c(struct S022298b8 *self, int arg);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveDarkScorpionGorgTheStrong(struct S022298b8 *self, int arg) {
    switch (self->fc) {
    case 1:
        return func_ov002_0223154c(self, arg);
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->bit0, 1, 1);
        break;
    }
    return 0;
}
