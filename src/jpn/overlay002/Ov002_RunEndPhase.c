#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

extern int (*data_ov002_022c830c[])(int);
extern int (*data_ov002_022c8280[])(int);
extern int (*data_ov002_022c8244[])(int);
extern int Ov002_CheckLastTurnLoneSide(int player);
extern void Ov002_QueueCommand(u16 command, u16, u16, u16);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int, int);
extern void func_ov002_021d9054(int, int, int);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, const char *format, const char *replacement);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
extern int Ov002_DestroySlotByCardId(int, int, int, int);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CountCounters1A90(int, int);
extern int Ov002_IsUnaffectedByTrap(int, int, int);
extern void Ov002_QueueChangeCountersByEffect(int, int, int, int);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int func_02030e50(int id);
extern int Ov002_CanOpposingCardDestroySlot(int, int, u16, int, int);
extern int func_ov002_021de850(int, int slot, int, u16 val);
extern int Ov002_GetLowestSteelScorpionValue(int, int);

int Ov002_RunEndPhase(void) {
    int player = DUEL.turnPlayer;
    int side;
    int skipTurn = (SLOT(player, PLAYER_EFFECTS).flags >> 24) & 1;
    char prompt[256];

    if (DUEL.stepState != 0 && Ov002_CheckLastTurnLoneSide(player) == 0) {
        return 0;
    }
    switch (DUEL.stepState) {
    case 0:
        if (skipTurn == 0) {
            Ov002_QueueCommand(
                    (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_END_PHASE, 0, 0, 0);
        }
        DUEL.stepState++;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
        return 0;
    case 1:
        if (skipTurn == 0) {
            Ov002_RecordEvent(EVENT_END_PHASE, 0);
            EFFECTS.chainLength = 0;
        }
        DUEL.stepState++;
        return 0;
    case 2:
        if (EFFECTS.chainLength != 0) {
            DUEL.stepState--;
            return 0;
        }
        DUEL.stepState++;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
    case 3: {
        u32 slot;
        for (slot = DUEL.scanIndex; slot < FIELD_SLOT; slot = ++DUEL.scanIndex) {
            int id = Ov002_GetSlotCardId(player, slot);
            if (id != 0 && SLOT(player, slot).faceUp != 0) {
                switch (id) {
                case COCOON_OF_EVOLUTION:
                    if (DUEL.scanIndex >= FIRST_BACK_ROW &&
                            !((SLOT(player, slot).flags >> 6) & 1) &&
                            Ov002_CanIncreaseSlotCounter(player, slot) != 0) {
                        func_ov002_021d9054(player, slot, 1);
                        DUEL.scanIndex++;
                        return 0;
                    }
                    break;
                case SPIRITUAL_ENERGY_SETTLE_MACHINE:
                    if (DUEL.scanIndex >= FIRST_BACK_ROW) {
                        switch (DUEL.phaseSubstep) {
                        case 0:
                            Ov002_QueueCardActivation(player, DUEL.scanIndex,
                                    COPY(SLOT(player, DUEL.scanIndex).card));
                            DUEL.phaseSubstep++;
                            break;
                        case 1:
                            if (DUEL.players[player & 1].handCount != 0) {
                                if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
                                    DUEL.dialogResult = 1;
                                } else {
                                    Ov002_FormatText(prompt, (const char *)0xee,
                                            Card_GetName(id));
                                    Ov002_AskYesNo((int)prompt);
                                }
                            } else {
                                DUEL.dialogResult = 0;
                            }
                            DUEL.phaseSubstep++;
                            break;
                        case 2:
                            if (DUEL.dialogResult) {
                                Ov002_RequestDiscard(player, 1, 0, 0);
                            } else {
                                Ov002_DestroySlotByCardId(player, slot, 0, 0);
                            }
                            DUEL.phaseSubstep = 0;
                            DUEL.scanIndex++;
                            break;
                        }
                        return 0;
                    }
                    break;
                case 0x1a9c:
                    if (DUEL.scanIndex >= FIRST_BACK_ROW &&
                            !((SLOT(player, slot).flags >> 6) & 1)) {
                        int target = Ov002_GetEquippedSlot(player, slot);
                        if (target != NO_LINK) {
                            if (Ov002_CountCounters1A90(target & 0xff, (target >> 8) & 0xff) != 0 &&
                                    Ov002_IsUnaffectedByTrap(target & 0xff, (target >> 8) & 0xff,
                                            (target & 0xff) != player) == 0) {
                                Ov002_QueueChangeCountersByEffect(
                                        target & 0xff, (target >> 8) & 0xff, -1, 0x1a90);
                                DUEL.scanIndex++;
                                return 0;
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
        DUEL.stepState++;
        DUEL.scanIndex = FIRST_BACK_ROW;
    case 4: {
        u32 slot;
        for (slot = DUEL.scanIndex; slot < FIELD_SLOT; slot = ++DUEL.scanIndex) {
            if (SLOT((1 - player), slot).card.id && SLOT((1 - player), slot).faceUp &&
                    Ov002_CanIncreaseSlotCounter((1 - player), slot)) {
                int id = SLOT((1 - player), slot).card.id;
                if (id == SWORDS_OF_REVEALING_LIGHT || id == NIGHTMARE_S_STEELCAGE ||
                        id == BIG_EVOLUTION_PILL) {
                    func_ov002_021d9054((1 - player), slot, 1);
                    if (!skipTurn) {
                        int counter = Ov002_GetSlotCounterBelowLimit((1 - player), slot);
                        if (counter + 1 == func_02030e50(id)) {
                            Ov002_DestroySlotByCardId((1 - player), slot, 0, 0);
                        }
                    }
                    DUEL.scanIndex++;
                    return 0;
                }
            }
        }
    }
        DUEL.stepState++;
        return 0;
    case 5: {
        for (side = 0; side < 2; side++) {
            int other = player ^ side;
            int slot;
            int targetPlayer, targetSlot;
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                if (SLOT(other, slot).card.id == EKIBYO_DRAKMORD && SLOT(other, slot).faceUp &&
                        Ov002_CanIncreaseSlotCounter(other, slot)) {
                    int target = Ov002_GetEquippedSlot(other, slot);
                    targetPlayer = (unsigned char)target;
                    targetSlot = (unsigned char)(target >> 8);
                    if (targetPlayer == player) {
                        func_ov002_021d9054(other, slot, 1);
                        if (!skipTurn && !((SLOT(other, slot).flags >> 6) & 1) &&
                                Ov002_GetSlotCounterBelowLimit(other, slot) + 1 == 2) {
                            int result = 0;
                            Ov002_QueueCardActivation(other, slot, COPY(SLOT(other, slot).card));
                            SLOT(other, slot).card.id = 0;
                            if (Ov002_CanOpposingCardDestroySlot(
                                        targetPlayer, targetSlot, EKIBYO_DRAKMORD, slot, 1)) {
                                result = Ov002_DestroySlotByCardId(targetPlayer, targetSlot,
                                        other != targetPlayer, EKIBYO_DRAKMORD);
                            }
                            SLOT(other, slot).card.id = EKIBYO_DRAKMORD;
                            if (result) {
                                func_ov002_021de850(other, slot, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
        DUEL.stepState++;
        DUEL.scanIndex = 0;
    case 6: {
        u32 slot;
        for (slot = DUEL.scanIndex; slot < MONSTER_SLOTS; slot = ++DUEL.scanIndex) {
            if (SLOT(player, slot).card.id) {
                int counter = Ov002_GetLowestSteelScorpionValue(player, slot);
                if (counter > 0) {
                    Ov002_QueueCommand(
                            (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_STEEL_SCORPION_COUNT,
                            slot, counter - 1, 0);
                    if (!skipTurn && counter - 1 == 0) {
                        Ov002_DestroySlotByCardId(player, slot, 1, 0);
                        DUEL.scanIndex++;
                        return 0;
                    }
                }
            }
        }
    }
        DUEL.stepState++;
        DUEL.scanIndex = 0;
    case 7:
        if (skipTurn) {
            DUEL.stepState = 20;
            return 0;
        }
        DUEL.stepState = 10;
    case 10:
        DUEL.stepState++;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
    case 11:
        /* Resume this table at the handler that yielded. */
        while (DUEL.phaseSubstep < 42) {
            if (data_ov002_022c830c[DUEL.phaseSubstep](player) == 0) {
                return 0;
            }
            DUEL.scanIndex = 0;
            DUEL.phaseSubstep++;
        }
        DUEL.stepState++;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
        return 0;
    case 12:
        /* This pass restarts at the first handler after each yield. */
        {
            u32 handler;
            DUEL.scanIndex = 0;
            for (handler = 0; handler < 35; handler++) {
                if (data_ov002_022c8280[handler](player) == 0) {
                    return 0;
                }
                DUEL.scanIndex = 0;
            }
        }
        DUEL.stepState = 20;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
        return 0;
    case 20:
        while (DUEL.phaseSubstep < 5) {
            if (data_ov002_022c8244[DUEL.phaseSubstep](player) == 0) {
                return 0;
            }
            DUEL.scanIndex = 0;
            DUEL.phaseSubstep++;
        }
        DUEL.stepState++;
        DUEL.phaseSubstep = 0;
        DUEL.scanIndex = 0;
        return 0;
    }
    return 1;
}
