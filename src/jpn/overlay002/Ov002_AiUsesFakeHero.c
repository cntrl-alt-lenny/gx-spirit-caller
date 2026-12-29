#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsNeoSpacian(int card);

int Ov002_AiUsesFakeHero(Ov002Effect *effect) {
    if (Ov002_CountInHand(effect->player, ELEMENTAL_HERO_NEOS)) {
        return Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsNeoSpacian) > 0;
    }
    return 0;
}
