#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

/* Needs Lord of D. face-up (not checked for event 35) and a hand card that can be listed. */
int Ov002_CanActivateTheFluteOfSummoningDragon(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(LORD_OF_D) == 0) {
            return 0;
        }
    }
    return Ov002_CanActivateSummonFromHandList(effect, context);
}
