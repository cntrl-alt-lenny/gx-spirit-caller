#include "game/ov002_ai.h"

extern const Ov002AiRule data_ov002_022c8ff0[];
extern const Ov002AiRule data_ov002_022c9010[];
extern int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule);

int Ov002_AiTryBattleCards(int player, int willAttack) {
    unsigned int i;
    const Ov002AiRule *rule;

    for (i = 0, rule = data_ov002_022c8ff0; i < 4; i++, rule++) {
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
        for (j = 0, secondRule = data_ov002_022c9010; j < 5; j++, secondRule++) {
            if (Ov002_AiTryActivateCard(player, secondRule)) {
                return 1;
            }
        }
    }
    return 0;
}
