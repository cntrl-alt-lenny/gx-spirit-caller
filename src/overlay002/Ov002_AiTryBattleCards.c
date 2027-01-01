#include "game/ov002_card_tables.h"
#include "game/ov002_ai.h"
#include "game/ov002_prediction.h"

int Ov002_AiTryBattleCards(int player, int willAttack) {
    unsigned int i;
    const Ov002AiRule *rule;

    for (i = 0, rule = (const Ov002AiRule *)gOv002_AiBattleCards; i < AI_BATTLE_CARDS; i++, rule++) {
        if (Ov002_AiTryActivateCard(player, rule)) {
            return 1;
        }
    }
    if (willAttack != 0) {
        return 0;
    }
    {
        const Ov002AiRule *secondRule;
        unsigned int j;
        for (j = 0, secondRule = (const Ov002AiRule *)gOv002_AiNoAttackCardRules;
                j < AI_NO_ATTACK_CARD_RULES; j++, secondRule++) {
            if (Ov002_AiTryActivateCard(player, secondRule)) {
                return 1;
            }
        }
    }
    return 0;
}
