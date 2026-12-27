/* Ov002_CanActivateGraveRemovalAtLowLife: C-39f stride-reuse. Bound 0xbb8 =
 * 0x868+0x350 derived from the live stride by mwcc. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf16c[];
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CanActivateWithListableCard(struct S *effect, int arg1);
int Ov002_CanActivateGraveRemovalAtLowLife(struct S *self, int arg1) {
    int v = *(int *)(data_ov002_022cf16c + (self->bit0 & 1) * 0x868);
    if (v > 0xbb8) return 0;
    if (Ov002_CanRemoveFromGrave(self->bit0, self->bit0) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg1);
}
