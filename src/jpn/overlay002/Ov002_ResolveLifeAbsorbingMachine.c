#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"

int Ov002_ResolveLifeAbsorbingMachine(Ov002Effect *effect) {
    Ov002_FindSlotNodeWhere(effect->player, PLAYER_EFFECTS, Ov002_QueueHalfLifeGainFrom14C0Node, effect);
    return 0;
}
