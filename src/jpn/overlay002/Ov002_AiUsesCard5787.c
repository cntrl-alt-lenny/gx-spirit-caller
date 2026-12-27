#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
extern int Card_IsArchfiend(int id);

int Ov002_AiUsesCard5787(Ov002Effect *effect) {
    int opponentOffset = ((1 - effect->player) & 1) * (int)sizeof(Ov002Player);

    if (*(int *)((char *)&DUEL + opponentOffset) > 2000) {
        return 0;
    }
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return Ov002_CountFaceUpMonstersWhere(effect->player, (void *)Card_IsArchfiend) >= 2;
}
