#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define SELECT_ATTACKER 3
#define PHASE_ACTION 13
#define MSG_SECOND_BATTLE 0xdd

extern int Ov002_AskYesNo(int text);
extern int Ov002_AskForPhase(int phases);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_HasAttackOption(int player, int slot, int mode);
extern int Ov002_CanAttack(int player, int slot, int mode);
extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_CanFinishAttacking(int player);
extern int Ov002_CanLeaveBattleForEndPhase(int player);
extern int Ov002_FindLastTurnAttacker(int player);
extern int Ov002_FindLastTurnDefender(int player);
extern int Ov002_IsLastTurnBattle(void);
/* Computer selects an attacker. */
extern int Ov002_AiChooseAttacker(int player, int mandatory);
extern int Ov002_AiTryBattleCards(int player, int willAttack);
extern int Ov002_StartScreenCommand(int command, int args, int second, int third);

/* Select the attacking monster or leave the Battle Phase. Last Turn fixes both slots. */
int Ov002_ChooseAttacker(int player) {
    int slot, target, hasTarget, attackerSlot, targetSlot, other, phases, willAttack;
    char *row;

    BATTLE.player = player;

    switch (DUEL.battleStepState) {
    case 0:
        BATTLE.direct = 0;
        BATTLE.shortRoute = 0;
        Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_SHOW_ATTACK_SELECTION), 0,
                0, 0);
        DUEL.battleStepState++;
        return 0;

    case 1:
        if (Ov002_IsLastTurnBattle()) {
            attackerSlot = Ov002_FindLastTurnAttacker(player);
            other = 1 - player;
            targetSlot = Ov002_FindLastTurnDefender(other);
            if (attackerSlot >= 0 && targetSlot >= 0 &&
                Ov002_CanAttack(player, attackerSlot, 1) &&
                Ov002_CanAttackMonster(player, attackerSlot, other, targetSlot, 1)) {
                BATTLE.slot = Ov002_FindLastTurnAttacker(player);
                BATTLE.fieldCostHandled = 0;
                BATTLE.monsterCostHandled = 0;
                return 1;
            }
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 0;
            return 0;
        }
        /* Clear the compulsory attack once no legal target remains. */
        if (Ov002_CountActiveCardsOf(player, ULTIMATE_TYRANNO, -1)) {
            row = (char *)&DUEL.players[player & 1];
            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot)) {
                if (Ov002_GetSlotCardId(player, slot) == ULTIMATE_TYRANNO &&
                        ((Ov002Player *)row)->slots[0].counter != 0) {
                    hasTarget = 0;
                    if (Ov002_CanAttack(player, slot, 1)) {
                        for (target = 0; target <= LAST_MONSTER_SLOT; target++) {
                            if (Ov002_CanAttackMonster(player, slot, 1 - player, target, 1)) {
                                hasTarget = 1;
                                break;
                            }
                        }
                    }
                    if (hasTarget == 0) {
                        Ov002_QueueSetSlotCounter(player, slot, 0);
                        return 0;
                    }
                }
            }
        }
        if (gOv002_PlayerTypes[player] == COMPUTER) {
            willAttack = Ov002_AiChooseAttacker(player, Ov002_CanFinishAttacking(player) == 0);
            if (Ov002_AiTryBattleCards(player, willAttack)) {
                DUEL.actionRunning = 1;
                return 0;
            }
            if (willAttack) {
                BATTLE.slot = gOv002_AiState.attackerSlot;
                BATTLE.fieldCostHandled = 0;
                BATTLE.monsterCostHandled = 0;
                BATTLE.replay = 0;
                return 1;
            }
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 0;
            return 0;
        }
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_HasAttackOption(player, slot, 1)) {
                Ov002_StartScreenCommand(SCREEN_POINT_TO_SLOT, player, slot, 0);
                break;
            }
        }
        Ov002_StartLocalSelection(SELECT_ATTACKER);
        DUEL.battleStepState++;
        return 0;

    case 2:
        if (DUEL.selectionDone) {
            if (DUEL.selectedAction == 0) {
                BATTLE.slot = DUEL.selectedArea + DUEL.selectedIndex;
                BATTLE.fieldCostHandled = 0;
                BATTLE.monsterCostHandled = 0;
                BATTLE.replay = 0;
                Ov002_StartScreenCommand(SCREEN_CHOOSE_TARGET, BATTLE.slot, 1 - player, -1);
                return 1;
            }
            DUEL.actionRunning = 1;
            DUEL.battleStepState--;
        } else {
            if (Ov002_CanFinishAttacking(player)) {
                if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, WEATHER_REPORT)) {
                    Ov002_AskYesNo(MSG_SECOND_BATTLE);
                    DUEL.battleStepState++;
                    return 0;
                }
                switch (DUEL.selectedAction - PHASE_ACTION) {
                case MAIN_PHASE_2:
                    DUEL.battleStep = END_BATTLE;
                    DUEL.battleStepState = 0;
                    DUEL.endAfterBattle = 0;
                    return 0;
                case END_PHASE:
                    if (Ov002_CanLeaveBattleForEndPhase(player)) {
                        DUEL.battleStep = END_BATTLE;
                        DUEL.battleStepState = 0;
                        DUEL.endAfterBattle = 1;
                        return 0;
                    }
                    break;
                }
            }
            DUEL.battleStepState++;
            DUEL.dialogResult = 0;
            return 0;
        }
        return 0;

    case 3:
        if (DUEL.dialogResult) {
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 0;
            return 0;
        }
        phases = 1 << BATTLE_PHASE;
        if (Ov002_CanFinishAttacking(player)) {
            phases |= 1 << MAIN_PHASE_2;
            if (Ov002_CanLeaveBattleForEndPhase(player)) {
                phases |= 1 << END_PHASE;
            }
        }
        Ov002_AskForPhase(phases);
        DUEL.battleStepState++;
        return 0;

    case 4:
        switch (DUEL.dialogResult) {
        case MAIN_PHASE_2:
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 0;
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, WEATHER_REPORT, 1);
            return 0;
        case END_PHASE:
            DUEL.battleStep = END_BATTLE;
            DUEL.battleStepState = 0;
            DUEL.endAfterBattle = 1;
            return 0;
        default:
            DUEL.battleStepState = 1;
            return 0;
        }
    }
    return 0;
}
