/* Ov002_ResolveDarkScorpionGorgTheStrong: C-39 — dispatch on fc; case 1 tails a helper
 * (arg passed through -> gotcha 7, keeps the tag temp in r2), case 2
 * feeds 1-bit0 to a helper; return 0. */
typedef unsigned short u16;
struct S022298b8 { u16 f0; u16 bit0:1; u16 rest:15; u16 _4; u16 _6; u16 _8; u16 _a; u16 fc; };
struct Ov002Effect;
extern int Ov002_ResolveReturnTargetToDeck(struct S022298b8 *self, struct Ov002Effect *arg);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveDarkScorpionGorgTheStrong(struct S022298b8 *self, struct Ov002Effect *arg) {
    switch (self->fc) {
    case 1:
        return Ov002_ResolveReturnTargetToDeck(self, arg);
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->bit0, 1, 1);
        break;
    }
    return 0;
}
