#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Returns all monsters of the other player to the hand. */
int Ov002_ResolveGuardianSphinx(Ov002Effect *effect) {
    Ov002_ReturnSlotsToHand(effect, 0x1f << ((1 - effect->player) << 4));
    return 0;
}
