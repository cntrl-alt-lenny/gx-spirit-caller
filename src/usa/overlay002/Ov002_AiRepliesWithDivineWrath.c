#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

int Ov002_AiRepliesWithDivineWrath(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int slot;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    slot = previous->slot;
    if (slot > 4) {
        return 0;
    }
    return TURN.flags & 1;
}
