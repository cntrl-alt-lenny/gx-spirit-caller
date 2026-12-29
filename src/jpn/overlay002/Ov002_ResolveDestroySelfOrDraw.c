#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

/* On the End Phase event the card destroys itself, if it is still in its slot. On any other event
 * the player draws. */
int Ov002_ResolveDestroySelfOrDraw(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_END_PHASE) {
        Ov002Slot *slots = DUEL.players[effect->player & 1].slots;

        if (effect->copy != COPY(slots[effect->slot].card)) {
            return 0;
        }
        Ov002_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
        return 0;
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
