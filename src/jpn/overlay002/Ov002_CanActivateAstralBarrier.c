/* Ov002_CanActivateAstralBarrier: optional arg1 vs self->f0 guard, then if f6_11==0x12
 * and (cd314[1]==bit0 && cd314[2]==0), guard
 * Ov002_CountFaceUpMonstersLinkedToId(cd314[1],0x1318)==0 -> 2. Final: self->f2's 2-bit
 * field at bits12-13 ==0. */
typedef unsigned short u16;
struct S02209c7cF2 { u16 bit0 : 1; u16 pad1_5 : 5; u16 f6_11 : 6; u16 f12_13 : 2; u16 pad14 : 2; };
struct S02209c7c { u16 f0; struct S02209c7cF2 f2; };

extern int gOv002_Battle[];
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);

int Ov002_CanActivateAstralBarrier(struct S02209c7c *self, unsigned short *arg1) {
    if (arg1 != 0) {
        if (*arg1 == self->f0)
            return 0;
    }
    if (self->f2.f6_11 == 0x12) {
        if (gOv002_Battle[1] == self->f2.bit0 && gOv002_Battle[2] == 0) {
            if (Ov002_CountFaceUpMonstersLinkedToId(gOv002_Battle[1], 0x1318) == 0)
                return 2;
        }
    }
    return self->f2.f12_13 == 0;
}
