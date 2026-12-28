/* Ov002_CanActivateDimensionDistortion: C-39f — unless b6_11==0x23, bail if table[bit0]
 * != 0; then tail helper(self, arg1). The arg1 pass-through keeps r1
 * live so the field/index temps land in r2/r3/ip (orig). base 022cf180. */
typedef unsigned short u16;
struct S762 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 b6_11:6; u16 b12_15:4; };
extern char gOv002_Duel_GraveCount[];
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonFromList(struct S762 *effect, struct Ov002Effect *arg1);
int Ov002_CanActivateDimensionDistortion(struct S762 *self, struct Ov002Effect *arg1) {
    if (self->b6_11 != 0x23) {
        if (*(int *)(gOv002_Duel_GraveCount + (self->bit0 & 1) * 0x868) != 0) return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
