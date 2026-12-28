/* Check the current turn's 0x1814 mark before calling Ov002_CanActivateSendSelfToLevelUp. */

#include "../game/ov002_effect.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSilentSwordsmanLV5(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_SlotHasCurrentTurnEffect(self->player, self->slot, 0x1814) == 0) return 0;
    return Ov002_CanActivateSendSelfToLevelUp(self, arg1);
}
