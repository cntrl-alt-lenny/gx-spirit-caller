#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"

/* Needs a face-up Lord of D., except under event 35. */
int Ov002_ResolveTheFluteOfSummoningDragon(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(LORD_OF_D) == 0) {
            return 0;
        }
    }
    return Ov002_ResolveSpecialSummonFromHand(effect, previous);
}
