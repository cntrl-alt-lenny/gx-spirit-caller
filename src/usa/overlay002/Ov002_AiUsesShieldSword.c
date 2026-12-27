#include "../game/ov002_ai.h"

extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiUsesShieldSword(Ov002Effect *effect) {
    int A, B, C, D;
    int max_ab;

    Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &A, &B, 1);
    Ov002_AiGetHighestAttackAndDefense(effect->player, &C, &D, 1);
    max_ab = (A > B) ? A : B;
    if (C > max_ab) {
        return 0;
    }
    max_ab = (A > B) ? A : B;
    return D > max_ab;
}
