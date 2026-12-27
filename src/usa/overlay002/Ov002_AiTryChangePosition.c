#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int data_ov002_022cd628[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern int Ov002_AiChooseSlotPosition(int player, int slot);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int Ov002_CanFlipSummon(int, int);
extern void Ov002_StartFlipSummon(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int limit, int self,
        int other);

int Ov002_AiTryChangePosition(int player, int slot, int ignoreAttackScores) {
    int position = AI_UNDECIDED;

    if (ignoreAttackScores == 0) {
        if (data_ov002_022cd628[slot] != 0) {
            position = 0;
        }
    }
    if (position == AI_UNDECIDED) {
        position = Ov002_AiChooseSlotPosition(player, slot);
    }
    if (Ov002_CanChangeBattlePosition(player, slot) == 0) {
        return 0;
    }
    if (position == AI_ATTACK_POSITION) {
        if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * sizeof(Ov002Player) + slot *
                sizeof(Ov002Slot)) == 0) {
            if (Ov002_CanFlipSummon(player, slot) != 0) {
                Ov002_StartFlipSummon(player, slot);
                return 1;
            }
        } else {
            if (*(unsigned short *)(data_ov002_022cf0c2 + (player & 1) * sizeof(Ov002Player) +
                    slot * sizeof(Ov002Slot)) != 0) {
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
        if (*(unsigned short *)(data_ov002_022cf0c2 + (player & 1) * sizeof(Ov002Player) + slot *
                sizeof(Ov002Slot)) == 0) {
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
