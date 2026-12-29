#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ResolveRemoveSelfKeepingEffects(Ov002Effect *effect) {
    if (effect->category == 1) {
        int player = effect->player;
        int slot = effect->slot;

        if (effect->copy != DUEL.players[player & 1].slots[slot].card.index * 2 +
                                DUEL.players[player & 1].slots[slot].card.player) {
            return 0;
        }
        if (DUEL.players[player & 1].slots[slot].active == 0) {
            return 0;
        }
        if (Ov002_RemoveSlotAndKeepEffects(effect, player, slot, 0x2000) != 0) {
            int controller = Ov002_GetSlotController(effect->player, effect->slot, 1);
            u16 value = (effect->copy << 3) + (controller << 2) + 1;

            Ov002_QueueAddPlayerEffect(effect->player, effect->id, 0x21, value);
        }
    }
    return 0;
}
