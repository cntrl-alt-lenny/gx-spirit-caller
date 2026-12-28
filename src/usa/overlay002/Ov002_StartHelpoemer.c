#include "../game/ov002_chain.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Mark the player with this copy until the end of the turn. */
int Ov002_StartHelpoemer(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, effect->copy);
    return 1;
}
