#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* AI_STATE.attackScores, reached through its own label. */
extern int gOv002_AiState_AttackScores[];

/* Flip Summon or change the monster's position. Unless ignoreAttackScores is set, a slot with an
 * attack score wants Attack Position. Returns 1 when something was done. */
int Ov002_AiTryChangePosition(int player, int slot, int ignoreAttackScores) {
    int position = AI_UNDECIDED;

    if (ignoreAttackScores == 0) {
        if (gOv002_AiState_AttackScores[slot] != 0) {
            position = AI_ATTACK_POSITION;
        }
    }
    if (position == AI_UNDECIDED) {
        position = Ov002_AiChooseSlotPosition(player, slot);
    }
    if (Ov002_CanChangeBattlePosition(player, slot) == 0) {
        return 0;
    }
    if (position == AI_ATTACK_POSITION) {
        if (SLOT(player, slot).faceUp == 0) {
            if (Ov002_CanFlipSummon(player, slot) != 0) {
                Ov002_StartFlipSummon(player, slot);
                return 1;
            }
        } else {
            if (SLOT(player, slot).battlePosition != 0) {
                if (Ov002_CountActiveCards(LEVEL_LIMIT_AREA_B) != 0) {
                    if (Ov002_GetSlotLevel(player, slot) >= 4) {
                        return 0;
                    }
                }
                Ov002_QueueChangePosition(player, slot, 0, 0, 0, 0);
                return 1;
            }
        }
    } else if (position == AI_DEFENCE_POSITION) {
        if (SLOT(player, slot).battlePosition == 0) {
            if (Ov002_CountActiveCards(FINAL_ATTACK_ORDERS) != 0) {
                return 0;
            }
            if (Ov002_CountActiveCards(LEVEL_LIMIT_AREA_A) != 0) {
                if (Ov002_GetSlotLevel(player, slot) <= 3) {
                    return 0;
                }
            }
            Ov002_QueueChangePosition(player, slot, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}
