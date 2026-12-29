#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

extern int Card_IsToken(int id);

int Ov002_ResolveRemoveTargetKeepingEffects(Ov002Effect *effect) {
    int player, slot;
    int copy, position, faceUp;
    int target;

    if (effect->category == 3) {
        if (effect->copy !=
                DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                        DUEL.players[effect->player & 1].slots[effect->slot].card.player) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].value != 0) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                copy = DUEL.players[player & 1].slots[slot].card.index * 2 +
                       DUEL.players[player & 1].slots[slot].card.player;
                if (!Ov002_RemoveSlotAndKeepEffects(effect, player, slot, 0x2000)) {
                    return 0;
                }
                if (!Card_IsToken(DUEL.players[player & 1].slots[slot].card.id)) {
                    position = DUEL.players[player & 1].slots[slot].value;
                    faceUp = DUEL.players[player & 1].slots[slot].active;
                    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 0x41,
                            (u16)((copy << 3) + (Ov002_GetSlotController(player, slot, 1) << 2) +
                                  (position << 1) + faceUp));
                    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 2, 0);
                }
            }
        }
        return 0;
    }
    return 0;
}
