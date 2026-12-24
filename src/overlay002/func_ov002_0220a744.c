/* func_ov002_0220a744: C-39 — guard on Ov002_CanRemoveFromGrave(bit0, bit0); else
 * tail func_021ff500(self, arg). */
typedef unsigned short u16;
struct S0220a744 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int func_ov002_021ff500(struct S0220a744 *self, int arg);
int func_ov002_0220a744(struct S0220a744 *self, int arg) {
    if (Ov002_CanRemoveFromGrave(self->bit0, self->bit0) == 0) return 0;
    return func_ov002_021ff500(self, arg);
}
