#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_prediction.h"

int Ov002_AiRunLateSummonsAndPositions(void) {
    int player = TURN.turnPlayer;
    int i;

    switch (AI_STATE.substep) {
    case 0:
        if (Ov002_AiTrySpecialSummon(player, 1)) {
            return 0;
        }
        AI_STATE.substep++;
    case 1:
        if (Ov002_AiTryEffectsAndFlips(player)) {
            return 0;
        }
        AI_STATE.substep++;
    case 2:
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (Ov002_AiTryChangePosition(player, i, 1)) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
