#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateRoyalTribute(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(effect->player, NECROVALLEY) == 0) {
            return 0;
        }
    }
    if (DUEL.players[(1 - effect->player) & 1].handCount != 0) {
        return 1;
    }
    return Ov002_CountMonstersInHand(effect->player) != 0;
}
