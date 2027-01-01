#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/ov002_resolve_moves.h"

int Ov002_ResolveSendSelfToGraveOrDraw(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_END_PHASE) {
        return Ov002_ResolveSendActiveSelfToGrave(effect, previous);
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
