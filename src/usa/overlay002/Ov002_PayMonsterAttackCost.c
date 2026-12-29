#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"

enum { MSG_CALL_COIN = 0x38, MSG_PICK_TRIBUTE = 0xe0 };
enum { ASK_TRIBUTE = 100, TAKE_TRIBUTE, RECHECK_ATTACK, TOSS_COIN = 200, CHECK_COIN };

/* Fixed 500 and 1000 life point payments use the cost command. A failed coin call queues loss of
 * half the current total. */
int Ov002_PayMonsterAttackCost(int player) {
    switch (DUEL.battleStepState) {
    case 0:
        if (BATTLE.monsterCostHandled != 0) {
            return 1;
        }
        if (Ov002_CanAttack(player, BATTLE.slot, 1) == 0) {
            Ov002_QueueCommand((u16)((player != 0 ? SECOND_PLAYER : 0) | DUEL_CMD_SET_ATTACK_USED),
                    (u16)BATTLE.slot, 1, 0);
            DUEL.battleStep = CHOOSE_ATTACKER;
            return 0;
        }
        Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
        BATTLE.monsterCostHandled = 1;
        {
            u32 flags, faceUp;
            int row, offset;

            row = PLAYER_OFFSET(player);
            offset = SLOT_OFFSET(BATTLE.slot);

            flags = gOv002_Duel.players[player & 1].slots[BATTLE.slot].flags;
            faceUp = gOv002_Duel.players[player & 1].slots[BATTLE.slot].faceUp;

            if (EFFECT_ACTIVE(faceUp, flags) != 0) {
                switch (Ov002_GetSlotCardId(player, BATTLE.slot)) {
                case MANGA_RYU_RAN:
                case TOON_MERMAID:
                case TOON_SUMMONED_SKULL:
                case BLUE_EYES_TOON_DRAGON:
                    Ov002_QueueLoseLifePointsAsCost(player, 500);
                    return 1;
                case DARK_ELF:
                case 0x18a4:
                    Ov002_QueueLoseLifePointsAsCost(player, 1000);
                    return 1;
                case PANTHER_WARRIOR:
                case INSECT_QUEEN:
                    DUEL.battleStepState = ASK_TRIBUTE;
                    return 0;
                case JIRAI_GUMO:
                    if (gOv002_PlayerTypes[player] == COMPUTER) {
                        DUEL.dialogResult = 0;
                    } else {
                        Ov002_AskForCoinChoice(MSG_CALL_COIN);
                    }
                    DUEL.battleStepState = TOSS_COIN;
                    return 0;
                }
            }
        }
        return 1;

    case ASK_TRIBUTE:
        Ov002_ShowPrompt(player, MSG_PICK_TRIBUTE);
        if (gOv002_PlayerTypes[player] == COMPUTER) {
            Ov002_AiPickTarget(player, 1, Ov002_FilterAttackTribute);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterAttackTribute);
        }
        DUEL.battleStepState++;
        return 0;

    case TAKE_TRIBUTE:
        if (DUEL.selectionDone != 0 && DUEL.selectedAction == PICK_TARGET) {
            Ov002_TributeOwnSlot(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            DUEL.battleStepState++;
            return 0;
        }
        DUEL.battleStepState--;
        return 0;

    case RECHECK_ATTACK:
        return Ov002_RecheckAttackChoices() == 0;

    case TOSS_COIN:
        Ov002_RequestCoinToss(player, BATTLE.slot, 1, DUEL.dialogResult);
        DUEL.battleStepState++;
        return 0;

    case CHECK_COIN:
        /* Reply 1 counts correct calls, reply 0 holds the coin itself. */
        if (DUEL.replyValues[1] == 0) {
            Ov002_QueueLoseLifePointsKindThree(player, DUEL.players[player & 1].lifePoints >> 1);
        }
        return 1;
    }
    return 1;
}
