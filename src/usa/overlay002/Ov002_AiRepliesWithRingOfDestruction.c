#include "../game/ov002_ai.h"

extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiRepliesWithRingOfDestruction(Ov002Effect *effect) {
    int attack, defence;
    int player = effect->player;

    Ov002_AiGetHighestAttackAndDefense(1 - player, &attack, &defence, 1);
    if (attack > -1) {
        int side = effect->player;
        int ownLife = DUEL.players[side & 1].lifePoints;
        if (attack < ownLife) {
            int opponentLife = DUEL.players[(1 - side) & 1].lifePoints;
            if (attack >= opponentLife) {
                return 1;
            }
            if (attack >= 1500) {
                int remainingLife = opponentLife - attack;
                if (remainingLife < ownLife) {
                    return 1;
                }
            }
        }
    }
    {
        int owner = effect->player;
        Ov002_AiGetHighestAttackAndDefense(owner, &attack, &defence, 1);
        if (attack > -1) {
            int side = effect->player;
            int ownLife = DUEL.players[side & 1].lifePoints;
            if (attack < ownLife) {
                int opponentLife = DUEL.players[(1 - side) & 1].lifePoints;
                if (attack >= opponentLife) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
