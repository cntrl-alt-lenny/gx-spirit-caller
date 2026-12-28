#include "../game/ov002_chain.h"

extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);

/* Returns all monsters of the other player to the hand. */
int Ov002_ResolveGuardianSphinx(Ov002Effect *effect) {
    Ov002_ReturnSlotsToHand(effect, 0x1f << ((1 - effect->player) << 4));
    return 0;
}
