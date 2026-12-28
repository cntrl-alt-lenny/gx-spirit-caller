/* Ov002_CanActivateCemetaryBomb: C-39f (1-bit0)-indexed 0x868-table -> v != 0. */
typedef unsigned short u16;
struct S02209160 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_GraveCount[];
int Ov002_CanActivateCemetaryBomb(struct S02209160 *self) {
    int v = *(int *)(gOv002_Duel_GraveCount + ((1 - self->bit0) & 1) * 0x868);
    return v != 0;
}
