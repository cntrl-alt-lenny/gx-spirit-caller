#include "../game/ov002_prediction.h"

extern int Card_IsMonster(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_AiWeighBattlePosition(int player, int attack, int defense);
extern int Ov002_AiGetCardPositionPreference(int player, int id, int faceUp, int specialSummon);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);
extern int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern int Ov002_AiGetTributeCount(int player, int copy, int checkSet);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);
extern void Ov002_AiPredictSummonedStats(int player, int id, int tributeCount, u16 *tributes,
        int *stats);
extern int Ov002_AiPrefersMonsterForSummonOrSet(int player, int card);
extern int Ov002_AiAtRiskOfLethalAttack(int player);

int Ov002_AiPickMonsterToSummonOrSet(int player, int *setMonster) {
    int stats[AI_STAT_WORDS];
    unsigned int i;
    int otherAttack;
    int ownAttack;
    int ownDefence;
    u16 tributes[3];
    int selected = -1;
    int summonMask;
    int canPay;
    int hasPreferredTribute;
    int ownBest;
    int id;
    int tributeCount;
    int chosen;
    int tribute;
    int power;
    int position;
    Ov002Player *row;

    hasPreferredTribute = Ov002_AiFindPreferredTribute(player, 1) != -1;
    /* Reuse the hand index for the opponent's unused DEF result. */
    Ov002_AiGetHighestAttackAndDefense(1 - player, &otherAttack, (int *)&i, 0);
    Ov002_AiGetHighestAttackAndDefense(player, &ownAttack, &ownDefence, 0);
    ownBest = ownAttack > ownDefence ? ownAttack : ownDefence;
    i = 0;
    /* Later qualifying hand cards replace earlier choices. */
    if (i < DUEL.players[player & 1].handCount) {
        row = &DUEL.players[player & 1];
        do {
            id = row->hand[i].id;
            if (Card_IsMonster(id) == 0) {
                continue;
            }
            if (Ov002_AiShouldKeepCard(player, 2, (u16)id) != 0) {
                continue;
            }
            summonMask = Ov002_GetNormalSummonOrSetMask(player, COPY(row->hand[i]));
            if (!summonMask) {
                continue;
            }
            tributeCount = Ov002_AiGetTributeCount(player, COPY(row->hand[i]), 1);
            canPay = 1;
            for (chosen = 0; chosen < tributeCount; chosen++) {
                tribute = Ov002_AiPickNextTribute(player, id, 0, chosen, tributes);
                if (tribute < 0) {
                    canPay = 0;
                    break;
                }
                if (Ov002_CountsAsTwoTributes(player, id, (unsigned char)tribute,
                        (unsigned char)((u16)tribute >> 8))) {
                    tributes[chosen++] = tribute;
                }
                tributes[chosen] = tribute;
            }
            if (!canPay) {
                continue;
            }
            position = Ov002_AiGetCardPositionPreference(player, id, 0, 0);
            Ov002_AiPredictSummonedStats(player, id, tributeCount, tributes, stats);
            if (position == AI_UNDECIDED) {
                position = Ov002_AiWeighBattlePosition(player, stats[AI_STAT_ATTACK],
                        stats[AI_STAT_DEFENCE]);
                if (position == AI_UNDECIDED) {
                    position = stats[AI_STAT_ATTACK] <= stats[AI_STAT_DEFENCE];
                }
            }
            /* Convert the position to the face-up summon choice. */
            position = !position;
            if (summonMask == NORMAL_SUMMON_MASK && position == 0) {
                continue;
            }
            if (summonMask == SET_MONSTER_MASK && position != 0) {
                continue;
            }
            power = stats[AI_STAT_ATTACK] > stats[AI_STAT_DEFENCE] ? stats[AI_STAT_ATTACK] :
                    stats[AI_STAT_DEFENCE];
            if (hasPreferredTribute && tributeCount != 0) {
                selected = i;
                *setMonster = position == 0;
            }
            if (power > otherAttack) {
                selected = i;
                *setMonster = position == 0;
            }
            if (Ov002_AiPrefersMonsterForSummonOrSet(player, id)) {
                selected = i;
                *setMonster = position == 0;
            }
            if (power > ownBest) {
                selected = i;
                *setMonster = position == 0;
            }
            if (tributeCount == 0) {
                selected = i;
                *setMonster = position == 0;
            }
        } while (++i < row->handCount);
    }
    if (selected > -1) {
        return selected;
    }
    if (Ov002_CountFreeMonsterZones(player)) {
        unsigned int card;
        int priority = Ov002_AiAtRiskOfLethalAttack(player) ? 1 : 2;
        i = 0;
        if (i < DUEL.players[player & 1].handCount) {
            row = &DUEL.players[player & 1];
            do {
                card = row->hand[i].id;
                if (!Card_IsMonster(card)) {
                    continue;
                }
                if (Ov002_GetHandCardLevel(player, COPY(row->hand[i])) > 4) {
                    continue;
                }
                if (Ov002_AiShouldKeepCard(player, priority, (u16)card)) {
                    continue;
                }
                summonMask = Ov002_GetNormalSummonOrSetMask(player, COPY(row->hand[i]));
                if (!summonMask) {
                    continue;
                }
                *setMonster = (summonMask & SET_MONSTER_MASK) != 0;
                return i;
            } while (++i < row->handCount);
        }
    }
    return -1;
}
