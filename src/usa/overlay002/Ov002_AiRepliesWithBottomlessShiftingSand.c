#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"

int Ov002_AiRepliesWithBottomlessShiftingSand(Ov002Effect *effect) {
    int opposingAttack, ownAttack, defence;

    if (Ov002_AiIsOpponentsEndPhase(effect) != 0 &&
            Ov002_CountMonsters(1 - effect->player) != 0) {
        Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &opposingAttack, &defence, 1);
        Ov002_AiGetHighestAttackAndDefense(effect->player, &ownAttack, &defence, 1);
        if (opposingAttack >= ownAttack) {
            return 1;
        }
    }
    return 0;
}
