#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_AiRunMainAndBattleStep(void);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CanFinishAttacking(int player);
extern int Ov002_AskForPhase(int phases);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_IsBattlePhaseSkipped(int player);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_RunBattleStep(int player);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_RunMainAndBattlePhases(void) {
    int slot;
    int player = DUEL.turnPlayer;
    int skipMainAndBattle = (DUEL.players[player & 1].slots[PLAYER_EFFECTS].flags >> 24) & 1;
    int skipMainOne = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, TIMEATER);

    switch (DUEL.stepState) {
    case 0:
        DUEL.endAfterBattle = 0;
        if (skipMainAndBattle != 0) {
            return 1;
        }
        if (skipMainOne) {
            DUEL.stepState = 10;
            return 0;
        }
        Ov002_QueueCommand(
                (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_MAIN_PHASE_ONE, 0, 0, 0);
        DUEL.selectionDone = 0;
        DUEL.stepState++;
        return 0;
    case 1:
        DUEL.stepState++;
    case 2:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            if (Ov002_AiRunMainAndBattleStep()) {
                DUEL.stepState = 30;
            }
            return 0;
        }
        Ov002_StartLocalSelection(2);
        DUEL.stepState++;
        return 0;
    case 3:
        if (DUEL.selectionDone) {
            DUEL.actionRunning = 1;
            DUEL.stepState--;
            return 0;
        }
        switch (DUEL.selectedAction - PHASE_ACTION_BASE) {
        case BATTLE_PHASE:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                DUEL.endAfterBattle = 0;
                DUEL.battleStep = 0;
                DUEL.stepState = 21;
                return 0;
            }
            break;
        case END_PHASE:
            if (Ov002_CanFinishAttacking(player)) {
                DUEL.stepState = 30;
                return 0;
            }
            break;
        }
        {
            int endMask = Ov002_CanFinishAttacking(player) ? 1 << END_PHASE : 0;
            int phaseMask = Ov002_CanStillEnterBattlePhase(player) ? 1 << BATTLE_PHASE : 0;
            phaseMask |= 1 << DUEL.phase;
            phaseMask |= endMask;
            Ov002_AskForPhase(phaseMask);
        }
        DUEL.stepState = 20;
        return 0;
    case 10:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            if (Ov002_CanStillEnterBattlePhase(player)) {
                DUEL.dialogResult = BATTLE_PHASE;
            } else {
                DUEL.dialogResult = END_PHASE;
            }
            DUEL.stepState = 20;
        } else {
            Ov002_ShowPrompt(player, 0x135);
            DUEL.stepState++;
        }
        return 0;
    case 11: {
        int battleMask;
        if (!Ov002_IsBattlePhaseSkipped(player) && Ov002_CanStillEnterBattlePhase(player)) {
            battleMask = 1 << BATTLE_PHASE;
        } else {
            battleMask = 0;
        }
        {
            int phaseMask = Ov002_CanFinishAttacking(player) ? 1 << END_PHASE : 0;
            phaseMask |= battleMask;
            Ov002_AskForPhase(phaseMask);
        }
    }
        DUEL.stepState = 20;
        return 0;
    case 20:
        switch (DUEL.dialogResult) {
        case BATTLE_PHASE:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                DUEL.endAfterBattle = 0;
                DUEL.battleStep = 0;
                DUEL.stepState++;
                return 0;
            }
            break;
        case END_PHASE:
            DUEL.stepState = 30;
            return 0;
        }
        DUEL.stepState = 2;
        return 0;
    case 21:
        if (DUEL.phase == MAIN_PHASE_1 || DUEL.phase == MAIN_PHASE_2) {
            Ov002_RecordEvent(EVENT_TO_BATTLE, 0);
        }
        DUEL.stepState++;
        return 0;
    case 22:
        if (Ov002_RunBattleStep(player)) {
            if (DUEL.endAfterBattle) {
                return 1;
            }
            Ov002_QueueCommand(
                    (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_MAIN_PHASE_TWO, 0, 0, 0);
            DUEL.stepState = 2;
        }
        return 0;
    case 30:
        if (DUEL.phase == MAIN_PHASE_1 || DUEL.phase == MAIN_PHASE_2) {
            Ov002Player *row = &DUEL.players[player & 1];

            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                int id = Ov002_GetSlotCardId(player, slot);
                if (id == 0x1954 && row->slots[slot].faceUp) {
                    Ov002CardWord *card = &row->slots[slot].card;
                    u32 trigger = ((u32)(player << 31) & 0x80000000) | 0x600000 |
                                  (((u32)slot << 16) & 0x1f0000) | (u16)id;
                    if (Ov002_TryTriggerEffect(trigger, (u16)COPY_AT(card), 0)) {
                        return 0;
                    }
                }
            }
            Ov002_RecordEvent(EVENT_TO_END, 0);
        }
        return 1;
    }
    return 0;
}
