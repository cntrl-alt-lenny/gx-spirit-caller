#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

/* Below every real amount, so the first candidate wins the comparison. */
#define NO_DAMAGE_YET (-0x10000)

extern int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern int Ov002_AiShouldAttemptAttack(int player, int attacker, int target, int checkCost);
extern void Ov002_AiPredictAttack(int player, int source, int target, int mandatory,
        Ov002AttackPrediction *out);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* Whether this monster should attack, with the prediction in out. If it can attack directly, only that
 * attack is judged. Otherwise the best of the attacks on monsters is kept, without those that
 * Ov002_AiShouldAttemptAttack turns down. A mandatory attack skips that test and always returns 1. */
int Ov002_AiEvaluateAttackTargets(int player, int attacker, int checkCost,
        Ov002AttackPrediction *out, int mandatory) {
    int opponent, slot, replace;
    Ov002Player *opposing;
    char *stats;
    Ov002AttackPrediction candidate;

    if (Ov002_CanAttackDirectlyWithoutBlockers(player, attacker) ||
            (Ov002_GetDirectAttackEffectMode(player, attacker, 1) &&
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
    opposing = &DUEL.players[opponent & 1];
    stats = AI_ROW(opponent);
    out->acceptable = 0;
    out->direct = 0;
    out->damageTaken = 0;
    out->damageDealt = NO_DAMAGE_YET;
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (!Ov002_CanAttackMonster(player, attacker, opponent, slot, 1)) {
            continue;
        }
        if (!mandatory && !Ov002_AiShouldAttemptAttack(player, attacker, slot, checkCost)) {
            continue;
        }
        replace = 0;
        Ov002_AiPredictAttack(player, attacker, slot, mandatory, &candidate);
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
                /* With equal damage: a target that is removed, one that is face down, or the higher
                 * defence. */
                if (candidate.removeTarget > out->removeTarget) {
                    replace = 1;
                } else if (opposing->slots[candidate.targetSlot].faceUp == 0) {
                    replace = 1;
                } else if (AI_CACHED(stats, candidate.targetSlot, AI_STAT_DEFENCE) >
                        AI_CACHED(stats, out->targetSlot, AI_STAT_DEFENCE)) {
                    replace = 1;
                }
            }
        }
        if (replace) {
            Ov002_CopyDuelBytes(out, &candidate, sizeof(Ov002AttackPrediction));
        }
    }
    return mandatory || out->acceptable != 0;
}
