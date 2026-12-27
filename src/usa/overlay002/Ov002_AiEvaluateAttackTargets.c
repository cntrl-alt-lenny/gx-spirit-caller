#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int func_ov002_021c023c(int player, int slot);
extern int func_ov002_021c026c(int, int, int);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanAttackMonster(int, int, int, int, int mode);
extern int Ov002_AiShouldAttemptAttack(int player, int attacker, int target, int checkCost);
extern void Ov002_AiPredictAttack(int player, int source, int target, int mandatory,
        Ov002AttackPrediction *out);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);

int Ov002_AiEvaluateAttackTargets(int player, int attacker, int checkCost,
        Ov002AttackPrediction *out, int mandatory) {
    int opponent, i, replace;
    char *row, *stats;
    Ov002AttackPrediction candidate;

    if (func_ov002_021c023c(player, attacker) || (func_ov002_021c026c(player, attacker, 1) &&
            !Ov002_CountActiveCardsOf(1 - player, SPIRIT_BARRIER, -1))) {
        if (mandatory || Ov002_AiShouldAttemptAttack(player, attacker, AI_DIRECT_TARGET,
                checkCost)) {
            Ov002_AiPredictAttack(player, attacker, AI_DIRECT_TARGET, mandatory, out);
            if (mandatory || out->damageDealt > 0) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    opponent = 1 - player;
    row = (char *)&DUEL.players[opponent & 1];
    stats = AI_ROW(opponent);
    out->acceptable = 0;
    out->direct = 0;
    out->damageTaken = 0;
    out->damageDealt = -0x10000;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (!Ov002_CanAttackMonster(player, attacker, opponent, i, 1)) {
            continue;
        }
        if (!mandatory && !Ov002_AiShouldAttemptAttack(player, attacker, i, checkCost)) {
            continue;
        }
        replace = 0;
        Ov002_AiPredictAttack(player, attacker, i, mandatory, &candidate);
        if (mandatory && out->acceptable == 0) {
            replace = 1;
        }
        if (candidate.acceptable > out->acceptable) {
            replace = 1;
        }
        if (candidate.acceptable == out->acceptable) {
            if (candidate.damageDealt > out->damageDealt) {
                replace = 1;
            } else if (candidate.damageDealt == out->damageDealt) {
                if (candidate.removeTarget > out->removeTarget) {
                    replace = 1;
                } else if (*(unsigned short *)(row + candidate.targetSlot * sizeof(Ov002Slot) +
                        0x38) == 0) {
                    replace = 1;
                } else if (AI_CACHED(stats, candidate.targetSlot,
                        AI_STAT_DEFENCE) > AI_CACHED(stats, out->targetSlot, AI_STAT_DEFENCE)) {
                    replace = 1;
                }
            }
        }
        if (replace) {
            Ov002_CopyDuelBytes((int)out, (int)&candidate, sizeof(Ov002AttackPrediction));
        }
    }
    return mandatory || out->acceptable != 0;
}
