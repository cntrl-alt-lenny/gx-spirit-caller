#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/ov002_resolve_moves.h"
#include "game/ov002_resolve_summon.h"

int Ov002_ResolveSummonFromListOrDraw(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_STANDBY) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
