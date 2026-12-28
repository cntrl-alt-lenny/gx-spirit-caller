#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

extern int Ov002_AiGetHighestEligibleAttack(int player, int skipSlot, int mode);
extern int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack,
        int useDefence);
extern int Ov002_CountMonsters(int player);
extern int Ov002_AiSumMonsterAttack(int viewer, int player);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountSetSpellTraps(int player);
extern int Ov002_CountInHandByType(int player, int type);

/* Attack or defence position for a monster with these values, or AI_UNDECIDED. The margin is how
 * far its attack may stay below the opponent's best, which counts as at least 1500. */
int Ov002_AiWeighBattlePosition(int player, int attack, int defense) {
    int margin;
    int shortfall;
    int opponent = 1 - player;
    int opposingAttack = Ov002_AiGetHighestEligibleAttack(opponent, -1, 0);
    int ownBest = Ov002_AiGetBestMonsterStat(player, player, -1, 1, 0);
    int ownDefence = Ov002_AiGetBestMonsterStat(player, player, -1, 0, 1);

    margin = 100;
    if (Ov002_CountMonsters(opponent) == 0 &&
            DUEL.players[opponent & 1].lifePoints <= Ov002_AiSumMonsterAttack(player, player) &&
            Ov002_CanStillEnterBattlePhase(player) != 0) {
        if (attack > 0) {
            return AI_ATTACK_POSITION;
        }
    }
    if (attack == 0) {
        return AI_DEFENCE_POSITION;
    }
    if (Ov002_CountActiveCardsOf(player, FAIRY_BOX, -1) != 0) {
        return AI_ATTACK_POSITION;
    }
    if (opposingAttack <= 1500) {
        opposingAttack = 1500;
    }
    shortfall = opposingAttack - attack;
    if (shortfall >= 1000) {
        return AI_DEFENCE_POSITION;
    }
    if (Ov002_CountSetSpellTraps(player) != 0) {
        if (Ov002_CountInHandByType(player, CARD_TYPE_SPELL) != 0) {
            margin = 300;
        }
    }
    if (Ov002_CountActiveCardsOf(opponent, ROBBIN_GOBLIN, -1) != 0) {
        margin = 0;
    }
    if (attack >= defense) {
        if (shortfall <= margin && DUEL.players[player & 1].lifePoints > margin) {
            return AI_ATTACK_POSITION;
        }
    } else {
        if (attack >= opposingAttack && attack >= 1700) {
            return AI_ATTACK_POSITION;
        }
        if (ownBest <= ownDefence) {
            ownBest = ownDefence;
        }
        if (defense >= ownBest && defense > 1500) {
            return AI_DEFENCE_POSITION;
        }
    }
    if (attack >= opposingAttack) {
        return AI_ATTACK_POSITION;
    }
    if (shortfall > margin) {
        return AI_DEFENCE_POSITION;
    }
    return AI_UNDECIDED;
}
