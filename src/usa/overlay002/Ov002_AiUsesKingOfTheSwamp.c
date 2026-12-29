#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesKingOfTheSwamp(Ov002Effect *effect) {
    if (Ov002_FindInDeckByName(effect->player, POLYMERIZATION) < 0) {
        return 0;
    }
    if (Ov002_AiHasCardInHandOrField(effect->player, POLYMERIZATION) != 0) {
        return 0;
    }
    {
        int onField = Ov002_CountMonsters(effect->player);
        int inHand = Ov002_CountMonstersInHand(effect->player);
        return (onField + inHand) >= 3;
    }
}
