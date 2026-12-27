/* Ov002_CanActivateWithFaceUpDragon: C-39 — if b6_11 == 0x23 return 1; else
 * return Ov002_CountFaceUpMonstersOfType(bit0, 1) > 0. */
typedef unsigned short u16;
struct S022044a4 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 b6_11:6; u16 b12_15:4; };
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
int Ov002_CanActivateWithFaceUpDragon(struct S022044a4 *self) {
    if (self->b6_11 == 0x23) return 1;
    return Ov002_CountFaceUpMonstersOfType(self->bit0, 1) > 0;
}
