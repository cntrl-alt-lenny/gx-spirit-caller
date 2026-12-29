#include "game/ov002_ai_cards.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanSummonElementalHeroNeoBubbleman(int player, int cardId) {
    if (Ov002_CountInHand(player, METAMORPHOSIS) == 0) {
        return 0;
    }
    return Ov002_HasRequiredSummonMonster(player, cardId);
}
