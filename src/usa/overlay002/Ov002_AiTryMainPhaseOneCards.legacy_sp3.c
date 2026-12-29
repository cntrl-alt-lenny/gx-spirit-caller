#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai.h"

int Ov002_AiTryMainPhaseOneCards(int player) {
    const Ov002AiRule *rule;
    unsigned int i;

    for (i = 0, rule = (const Ov002AiRule *)gOv002_AiMainPhaseOneCards; i < 185; i++, rule++) {
        if (Ov002_AiTryActivateCard(player, rule)) {
            return 1;
        }
    }
    return 0;
}
