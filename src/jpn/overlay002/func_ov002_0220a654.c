typedef unsigned short u16;
struct S0220a744 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int func_ov002_021ff410(struct S0220a744 *self, int arg);
int func_ov002_0220a654(struct S0220a744 *self, int arg) {
    if (Ov002_CanRemoveFromGrave(self->bit0, self->bit0) == 0) return 0;
    return func_ov002_021ff410(self, arg);
}
