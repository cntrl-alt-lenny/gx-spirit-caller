/* Require a face-up 0x1a77 before calling Ov002_ResolveSummonNamedListChoice. */
#include "game/ov002_extra_cards.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveChrysalisDolphin(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpCards(NEO_SPACE) == 0) {
        return 0;
    }
    return Ov002_ResolveSummonNamedListChoice(effect, previous);
}
