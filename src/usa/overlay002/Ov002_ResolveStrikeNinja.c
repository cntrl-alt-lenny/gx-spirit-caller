#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* The player effect keeps the copy, its controller and its battle position. */
int Ov002_ResolveStrikeNinja(Ov002Effect *effect) {
    if (effect->category == 3) {
        Ov002CardWord *card = &DUEL.players[effect->player & 1].slots[effect->slot].card;
        int position, controller;

        if (effect->copy != card->index * 2 + card->player) {
            return 0;
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
            return 0;
        }
        if (Ov002_RemoveSlotFromPlay(effect, effect->player, effect->slot, 0) != 0) {
            position = DUEL.players[effect->player & 1].slots[effect->slot].battlePosition;
            controller = Ov002_GetSlotController(effect->player, effect->slot, 1);
            Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1,
                    (u16)((effect->copy << 3) + (controller << 2) + (position << 1) + 1));
        }
    }
    return 0;
}
