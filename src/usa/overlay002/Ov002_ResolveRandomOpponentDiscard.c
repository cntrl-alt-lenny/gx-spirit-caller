#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_RequestRandomDiscard(1 - effect->player, 1, 1);
    return 0;
}
