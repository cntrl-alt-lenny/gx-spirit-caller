#include "../game/ov002_ai.h"

extern const Ov002AiRule gOv002_AiMainPhaseOneCards[];
extern int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule);

int Ov002_AiTryMainPhaseOneCards(int player) {
    const Ov002AiRule *rule;
    unsigned int i;

    for (i = 0, rule = gOv002_AiMainPhaseOneCards; i < 185; i++, rule++) {
        if (Ov002_AiTryActivateCard(player, rule)) {
            return 1;
        }
    }
    return 0;
}
