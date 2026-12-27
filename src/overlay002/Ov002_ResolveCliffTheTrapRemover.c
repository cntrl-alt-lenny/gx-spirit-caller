/* Ov002_ResolveCliffTheTrapRemover: C-39 — dispatch on fc; case 2 feeds 1-bit0 to a
 * helper; return 0. */
typedef unsigned short u16;
struct S02227d58 { u16 f0; u16 bit0:1; u16 rest:15; u16 _4; u16 _6; u16 _8; u16 _a; u16 fc; };
extern int Ov002_TryDestroyFirstTarget(struct S02227d58 *self);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveCliffTheTrapRemover(struct S02227d58 *self) {
    switch (self->fc) {
    case 1:
        Ov002_TryDestroyFirstTarget(self);
        break;
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->bit0, 2, 1);
        break;
    }
    return 0;
}
