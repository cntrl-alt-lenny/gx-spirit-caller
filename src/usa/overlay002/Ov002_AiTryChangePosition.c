#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

/* AI_STATE.attackScores, reached through its own label. */
extern int gOv002_AiState_AttackScores[];
extern int Ov002_AiChooseSlotPosition(int player, int slot);
extern int Ov002_CanChangeBattlePosition(int player, int slot);
extern int Ov002_CanFlipSummon(int player, int slot);
extern void Ov002_StartFlipSummon(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);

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
