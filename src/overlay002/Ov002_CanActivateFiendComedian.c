/* Ov002_CanActivateFiendComedian: C-39f self-consumed variant — helper(bit0,
 * 1-bit0, table[1-bit0]) != 0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_GraveCount[];
extern int Ov002_CanRemoveFromGrave(int a, int b);
int Ov002_CanActivateFiendComedian(struct S *self) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_GraveCount + ((1 - self->bit0) & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanRemoveFromGrave(self->bit0, 1 - self->bit0) != 0;
}
