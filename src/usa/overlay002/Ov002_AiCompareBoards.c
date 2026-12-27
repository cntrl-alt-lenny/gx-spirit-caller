#include "../game/ov002_ai.h"

extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);
extern int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);

int Ov002_AiCompareBoards(int player) {
    int opponent;
    int theirAttack, theirDefence, ourAttack, ourDefence;
    int strongest;
    int eligibleAttack;

    opponent = 1 - player;
    Ov002_AiGetHighestAttackAndDefense(opponent, &theirAttack, &theirDefence, 0);
    Ov002_AiGetHighestAttackAndDefense(player, &ourAttack, &ourDefence, 0);
    strongest = theirDefence;
    if (theirAttack > strongest) {
        strongest = theirAttack;
    }
    if (ourAttack > strongest) {
        return AI_AHEAD;
    }
    strongest = ourAttack;
    if (ourAttack <= ourDefence) {
        strongest = ourDefence;
    }
    if (theirAttack > strongest) {
        return AI_BEHIND;
    }
    eligibleAttack = Ov002_AiGetHighestEligibleAttack(opponent, -1, 0);
    if (eligibleAttack >= 2000) {
        return AI_FACING_2000_ATK;
    }
    return AI_EVEN;
}
