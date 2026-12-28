#include "../game/ov002_ai.h"

extern int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
extern int Ov002_CountMonsters(int player);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiRepliesWithBottomlessShiftingSand(Ov002Effect *effect) {
    int opposingAttack, ownAttack, defence;

    if (Ov002_AiIsOpponentsEndPhase(effect) == 0) {
        goto fail;
    }
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        goto fail;
    }
    Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &opposingAttack, &defence, 1);
    Ov002_AiGetHighestAttackAndDefense(effect->player, &ownAttack, &defence, 1);
    if (opposingAttack >= ownAttack) {
        return 1;
    }
fail:
    return 0;
}
