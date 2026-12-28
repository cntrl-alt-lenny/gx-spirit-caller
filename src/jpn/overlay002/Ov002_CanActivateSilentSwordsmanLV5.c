#include "../game/ov002_effect.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSilentSwordsmanLV5(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, SILENT_SWORDSMAN_LV5) == 0) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, previous);
}
