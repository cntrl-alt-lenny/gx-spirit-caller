#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_resolve.h"

/* Change the defending monster's position while the attack is pending. */
int Ov002_ResolveChangeBattleDefenderPosition(Ov002Effect *effect, Ov002Effect *previous) {
    u32 flags = TURN.flags;

    if (flags & 1) {
        return 0;
    }
    if (!((flags >> 1) & 1)) {
        return 0;
    }
    return Ov002_ResolveSwitchTargetByPosition(effect, previous);
}
