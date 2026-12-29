#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanActivateSilentSwordsmanLV5(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, SILENT_SWORDSMAN_LV5) == 0) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, previous);
}
