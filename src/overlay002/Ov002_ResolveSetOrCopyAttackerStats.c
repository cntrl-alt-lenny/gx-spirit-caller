#include "game/ov002_battle.h"
#include "game/ov002_turn.h"
#include "game/card_ids.h"
#include "game/ov002_duel.h"
#include "game/ov002_core.h"
#include "game/ov002_effect.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
                                     int kindAndParameter, unsigned short value);
int Ov002_ResolveSetOrCopyAttackerStats(Ov002Effect *effect) {
    int out[11];
    int side, idx, value;
    Ov002Slot *slot = &gOv002_Duel.players[effect->player & 1].slots[effect->slot];
    if (effect->copy != slot->card.index * 2 + slot->card.player) {
        return 0;
    }
    if (gOv002_Duel.players[effect->player & 1].slots[effect->slot].active == 0) {
        return 0;
    }
    if (effect->event == EVENT_END_PHASE) {
        value = Ov002_GetSlotEffectValue(effect->player, effect->slot,
                                         EFFECT_KEY_TRAP_MONSTER_RESERVATION);
        side = effect->player;
        if ((unsigned char)value == side && Ov002_CanTurnMonsterFaceDown(side) != 0) {
            Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
        }
    } else {
        side = gOv002_Battle.player;
        idx = gOv002_Battle.slot;
        if (gOv002_Duel.players[side & 1].slots[idx].card.id != 0 &&
            gOv002_Duel.players[side & 1].slots[idx].active != 0) {
            Ov002_ComputeCardStats(side, idx, (Ov002CardStats *)out);
            value = out[5];
            if (value > 0xffff) {
                value = 0xffff;
            }
            Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, (u16)value);
            value = out[6];
            if (value > 0xffff) {
                value = 0xffff;
            }
            Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, (u16)value);
        }
    }
    return 0;
}
