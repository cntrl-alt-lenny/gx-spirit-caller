#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_ResolveSwitchTargetByPosition(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* Only while bit 1 of the duel flags is set and bit 0 (a battle is worked out) is clear. */
int Ov002_ResolveSwitchTargetOnFlagTwo(Ov002Effect *effect, Ov002Effect *previous) {
    u32 flags = TURN.flags;

    if (flags & 1) {
        return 0;
    }
    if (!((flags >> 1) & 1)) {
        return 0;
    }
    return Ov002_ResolveSwitchTargetByPosition(effect, previous);
}
