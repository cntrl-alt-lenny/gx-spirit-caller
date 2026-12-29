#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartCheckSourceAndQueueActivation(Ov002Effect *effect) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        unsigned int location = Ov002_FindCard(effect->copy);
        if ((u8)location == effect->player && (u8)((u16)location >> 8) == effect->slot) {
            if ((u16)(location >> 16) != 0xffff &&
                    SLOT(effect->player, effect->slot).faceUp != 0) {
                Ov002_QueueSetSlotFlag(effect->player, effect->slot, 5, 1);
                Ov002_QueueRemoveSlotEffect(effect->player, effect->slot, 0x1174, 1);
            }
            Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
            return 1;
        }
        if (effect->id == 0x1a90 && Ov002_CountFittingSlots(effect)) {
            Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
            return 1;
        }
        return -1;
    }
    Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
    return 1;
}
