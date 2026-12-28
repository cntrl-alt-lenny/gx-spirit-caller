#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInExtraDeckById(int player, int cardId);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveSummonStoredFusion(Ov002Effect *effect) {
    int extraIndex;

    extraIndex = Ov002_FindInExtraDeckById(effect->player, effect->targets[0]);

    if (((int (*)(int, int))Ov002_CanSpecialSummon)(effect->player,
            effect->locationFlags) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (extraIndex >= 0) {
        Ov002_StartSpecialSummonAskPosition(effect->player, &DUEL.players[effect->player &
                1].extra[extraIndex], 1,
                0);
    }
    return 0;
}
