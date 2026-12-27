#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "game/ov002_decision_cards.h"

extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern int Ov002_AiShouldAvoidListCard(int effectId, int index);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetFrame(int id);
extern int Card_GetFlipKind(int id);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiChooseWorthwhileRevival(Ov002Effect *effect) {
    int id;
    int score;
    int opposingAttack, opposingDefence;
    int bestOpposingStat;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) < 0) {
        goto fail;
    }
    if (Ov002_AiShouldAvoidListCard(effect->id, CARD_LIST.chosen) != 0) {
        goto fail;
    }
    id = (Ov002_GetChosenListCard())->id;
    {
        int sourceId = effect->id;
        if (sourceId > BOOK_OF_LIFE) {
            goto checkHigherIds;
        }
        if (sourceId >= BOOK_OF_LIFE) {
            goto useBestStat;
        }
        if (sourceId != SILENT_FIEND) {
            goto useAttack;
        }
        goto useDefence;
    checkHigherIds:
        if (sourceId > RE_FUSION) {
            goto useAttack;
        }
        if (sourceId < FULFILLMENT_OF_THE_CONTRACT) {
            goto useAttack;
        }
        if (sourceId == FULFILLMENT_OF_THE_CONTRACT) {
            goto useDefence;
        }
        if (sourceId != RE_FUSION) {
            goto useAttack;
        }
        goto useBestStat;
    }
useDefence:
    score = Card_GetDefence(id);
    goto compareStats;
useBestStat: {
    int bestStat;
    if (Card_GetAttack(id) > Card_GetDefence(id)) {
        bestStat = Card_GetAttack(id);
    } else {
        bestStat = Card_GetDefence(id);
    }
    score = bestStat;
}
    goto compareStats;
useAttack:
    score = Card_GetAttack(id);
compareStats:
    Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &opposingAttack, &opposingDefence, 0);
    if (score > 1700) {
        {
            int defence = opposingDefence;
            bestOpposingStat = opposingAttack;
            if (opposingAttack <= defence) {
                bestOpposingStat = defence;
            }
        }
        if (score >= bestOpposingStat - 500) {
            goto success;
        }
    }
    if (score <= 1000) {
        goto fail;
    }
    if (Card_GetFrame(id) == 0) {
        goto fail;
    }
    if (Card_GetFlipKind(id) != 0) {
        goto fail;
    }
success:
    return 1;
fail:
    return 0;
}
