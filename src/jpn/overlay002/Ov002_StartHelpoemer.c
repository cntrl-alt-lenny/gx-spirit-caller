#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"

/* Mark the player with this copy until the end of the turn. */
int Ov002_StartHelpoemer(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, effect->copy);
    return 1;
}
