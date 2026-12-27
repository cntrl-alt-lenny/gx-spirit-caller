#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(int, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int func_ov002_021ca310(int, int);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern int Ov002_CanSpecialSummon(int);

int Ov002_ResolveSummonSelfFromHand(Ov002Effect *effect) {
    int handIndex;

    handIndex = Ov002_FindInHand(effect->player, effect->copy);
    if (handIndex < 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (((int (*)(int))Ov002_CanSpecialSummon)(effect->player) == 0) {
        return 0;
    }
    if (func_ov002_021ca310(effect->player, effect->id) == 0) {
        return 0;
    }
    {
        char *rowBase = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player);
        Ov002CardWord *arr = (Ov002CardWord *)(rowBase + 0x120);
        func_ov002_0227acc8(effect->player, &arr[handIndex], 1, (int)effect->id << 16);
    }
    return 0;
}
