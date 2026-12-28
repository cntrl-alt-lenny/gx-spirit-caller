#include "../game/ov002_effect.h"

/* Ov002_CanTributeAllOrUseCopyEffect: branch on self+0x2's bits[13:12]. When ==2:
 * gate chain (Ov002_CanSpecialSummon, Ov002_CountInHand, Ov002_CountTributableMonstersExcept) then
 * compare Ov002_CountMonsters's
 * result. Otherwise: return Ov002_GetCopyEffectValue(self+0x4's bits[14:6],
 * self->id) > 0.
 */

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CountMonsters(int player);
extern int Ov002_GetCopyEffectValue(int copy, int effectId);

int Ov002_CanTributeAllOrUseCopyEffect(Ov002Effect *self, Ov002Effect *unusedPrevious) {
    int last;

    if (self->category == 2) {
        if (Ov002_CanSpecialSummon(self->player) == 0)
            return 0;
        if (Ov002_CountInHand(self->player, self->id) == 0)
            return 0;

        last = Ov002_CountTributableMonstersExcept(self->player, -1);
        if (last != 0) {
            return last == Ov002_CountMonsters(self->player);
        }
        return 0;
    }

    return Ov002_GetCopyEffectValue(self->copy, self->id) > 0;
}
