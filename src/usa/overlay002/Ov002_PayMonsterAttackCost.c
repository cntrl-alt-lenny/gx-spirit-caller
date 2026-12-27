#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum { MSG_CALL_COIN = 0x38, MSG_PICK_TRIBUTE = 0xe0 };
enum { ASK_TRIBUTE = 100, TAKE_TRIBUTE, RECHECK_ATTACK, TOSS_COIN = 200, CHECK_COIN };

extern int func_ov002_021be2a4(int player, int slot, int mode);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
extern void func_ov002_021df6dc(int player, int amount);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskForCoinChoice(int text);
extern void func_ov002_021dea38(int, int);
extern void func_ov002_02259204(int filter);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));
extern int Ov002_FilterAttackTribute(int player, int area, int index);
extern int Ov002_RecheckAttackChoices(void);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

/* Charge the attacking monster's own cost once, even if the attack is replayed. */
int Ov002_PayMonsterAttackCost(int player) {
    switch (DUEL.battleStepState) {
    case 0:
        if (BATTLE.monsterCostHandled != 0) {
            return 1;
        }
        if (func_ov002_021be2a4(player, BATTLE.slot, 1) == 0) {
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

            flags = *(u32 *)(data_ov002_022cf0cc + row + offset);
            faceUp = *(u16 *)(data_ov002_022cf0c4 + row + offset);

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
                    if (data_ov002_022cd664[player] == COMPUTER) {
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
        if (data_ov002_022cd664[player] == COMPUTER) {
            Ov002_AiPickTarget(player, 1, Ov002_FilterAttackTribute);
        } else {
            func_ov002_02259204((int)Ov002_FilterAttackTribute);
        }
        DUEL.battleStepState++;
        return 0;

    case TAKE_TRIBUTE:
        if (DUEL.selectionDone != 0 && DUEL.selectedAction == PICK_TARGET) {
            func_ov002_021dea38(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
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
            func_ov002_021df6dc(player, DUEL.players[player & 1].lifePoints >> 1);
        }
        return 1;
    }
    return 1;
}
