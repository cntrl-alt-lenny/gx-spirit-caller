#include "../game/ov002_ai.h"

extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Card_GetAttack(int id);
extern int Ov002_AiSumMonsterAttack(int viewer, int player);

int Ov002_AiUsesCard5181(Ov002Effect *effect) {
    int playerOffset = (effect->player & 1) * (int)sizeof(Ov002Player);
    int ownLife = *(int *)((char *)&DUEL + playerOffset);
    int player;
    int id;
    int attack;
    int sum;
    int opponentOffset;
    int opponentLife;

    if (ownLife > 4000) {
        return 0;
    }
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) < 0) {
        goto fail;
    }
    id = Ov002_GetChosenListCard()->id;
    player = effect->player;
    attack = Card_GetAttack(id);
    sum = attack + Ov002_AiSumMonsterAttack(player, player);
    opponentOffset = ((1 - effect->player) & 1) * (int)sizeof(Ov002Player);
    opponentLife = *(int *)((char *)&DUEL + opponentOffset);
    if (sum >= opponentLife) {
        return 1;
    }
fail:
    return 0;
}
