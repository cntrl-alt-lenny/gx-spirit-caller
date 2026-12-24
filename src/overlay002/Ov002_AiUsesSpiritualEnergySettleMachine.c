/* Ov002_AiUsesSpiritualEnergySettleMachine: C-39b helper(bit0) early-return + helper2(self,bit0) bool tail.
 *
 *   if (helper1(self->f2.bit0, TAG) == 0) return 0;
 *   return helper2(self, self->f2.bit0) > 1;
 */

struct F02291fa8_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02291fa8_Self { unsigned short f0; struct F02291fa8_F2 f2; };

extern int Ov002_CountFaceUpMonstersWhere(unsigned int bit, int (*fnref)(int));
extern int func_ov002_021ff2c8(struct F02291fa8_Self *self, unsigned int bit);
extern int Card_IsSpirit(int);

int Ov002_AiUsesSpiritualEnergySettleMachine(struct F02291fa8_Self *self) {
    if (Ov002_CountFaceUpMonstersWhere(self->f2.bit0, Card_IsSpirit) != 0) {
        return func_ov002_021ff2c8(self, self->f2.bit0) > 1;
    }
    return 0;
}
