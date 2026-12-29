#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveEquipSelfFromGrave(Ov002Effect *effect) {
    int packed;
    int targetPlayer, targetSlot, index;

    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(effect->player) == -1) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &packed) != 0) {
        targetPlayer = (unsigned char)packed;
        targetSlot = (unsigned char)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            index = Ov002_FindFreeSpellZone(effect->player);
            Ov002_QueueMoveCopyToSlot(effect->player, GRAVE, effect->copy, effect->player, index, 1,
                    0);
            Ov002_QueueEquipLink(effect->player, (u16)((unsigned char)effect->player |
                    ((unsigned char)index << 8)), (u16)((unsigned char)targetPlayer |
                            ((unsigned char)targetSlot <<
                    8)));
        }
    }
    return 0;
}
