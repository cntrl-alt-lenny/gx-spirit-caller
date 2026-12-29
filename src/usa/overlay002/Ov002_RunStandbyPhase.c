#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

#define TURN_SIDE (*(Ov002Player *)((char *)&DUEL + (player & 1) * (int)sizeof(Ov002Player)))

extern char gOv002_Duel_PlayerFlags[], gOv002_Duel_PlayerEffectHead[];
extern char *Card_GetName(int id);
extern int Card_IsMonster(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern int Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId,
        int sourcePlayer);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CountSpellCountersOf(int player);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_TributeOwnSlot(int a, int b);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueHandShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip);
extern void Ov002_UpdatePumpking(int standbyPlayer, int skip);
extern void Ov002_UpdateViserDes(int player, int slot, int skip);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetStandbyLifePointCost(int cardId);
extern int Ov002_FilterStandbyTribute(int player, int area, int index);
extern int Ov002_FilterStandbySpellCounter(int player, int area, int index);
extern int Ov002_AiCompareBoards(int player);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

int Ov002_RunStandbyPhase(void) {
    int id, destroy;
    int slot;
    int player = TURN.turnPlayer;
    unsigned skip = 1;
    int skipTurn = (*(u32 *)(gOv002_Duel_PlayerFlags + PLAYER_OFFSET(player)) >> 24) & 1;
    u32 handler;
    char costPrompt[0x100], costText[0x100], tributePrompt[0x100], counterPrompt[0x100];

    if (!skipTurn &&
            Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, SOLOMON_S_LAWBOOK) == 0) {
        skip = 0;
    }
    switch (TURN.stepState) {
    case 0:
        if (skip) {
            if (!skipTurn) {
                Ov002_ShowPrompt(player, 0x134);
            }
            TURN.stepState = 200;
            return 0;
        }
        Ov002_QueueCommand(
                (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_STANDBY_PHASE), 0, 0, 0);
        TURN.stepState++;
        TURN.phaseSubstep = 0;
        TURN.scanIndex = 0;
        return 0;
    case 1:
        for (handler = 0; handler < 4; handler++) {
            if (!gOv002_StandbyPhaseRepeatedSteps[handler](player)) {
                return 0;
            }
        }
        while (TURN.phaseSubstep < 67) {
            if (!gOv002_StandbyPhaseSteps[TURN.phaseSubstep](player)) {
                return 0;
            }
            TURN.scanIndex = 0;
            TURN.phaseSubstep++;
        }
        TURN.stepState++;
        return 0;
    case 2:
        Ov002_RecordEvent(EVENT_STANDBY, 0);
        EFFECTS.chainLength = 0;
        TURN.stepState++;
        return 0;
    case 3:
        if (EFFECTS.chainLength) {
            TURN.stepState--;
            return 0;
        }
        for (handler = 0; handler < 4; handler++) {
            if (!gOv002_StandbyPhaseRepeatedSteps[handler](player)) {
                return 0;
            }
        }
        TURN.stepState = 100;
        return 0;
    case 100:
        TURN.phaseSubstep = 0;
        TURN.scanIndex = 0;
        TURN.stepState++;
    case 101: {
        /* Check upkeep on both sides before the turn player pays the automatic costs. */
        while (TURN.phaseSubstep < 2) {
            for (; TURN.scanIndex < FIELD_SLOT; TURN.scanIndex++) {
                slot = TURN.scanIndex;
                int row = TURN.phaseSubstep;
                int side = player ^ row;
                Ov002Player *rowCards = &DUEL.players[(player ^ row) & 1];
                if (rowCards->slots[slot].card.id && rowCards->slots[slot].faceUp) {
                    id = Ov002_GetSlotCardId(side, slot);
                    destroy = 0;
                    if (Card_IsMonster(id)) {
                        if (slot < MONSTER_SLOTS) { /* monster slot */
                        } else {
                            continue;
                        }
                    } else {
                        if (slot < MONSTER_SLOTS) {
                            continue;
                        }
                    }
                    {
                        switch (id) {
                        case THE_REGULATION_OF_TRIBE:
                        case 0x144a:
                            if (side == player) {
                                Ov002_QueueCardActivation(
                                        player, slot, COPY(TURN_SIDE.slots[slot].card));
                                if (Ov002_CountTributableMonstersExcept(
                                            player, (u16)((u8)player | ((u8)slot << 8))) > 0) {
                                    TURN.stepState = 120;
                                    return 0;
                                }
                                destroy = 1;
                            }
                            break;
                        case MESSENGER_OF_PEACE:
                        case IMPERIAL_ORDER:
                        case MIRROR_WALL:
                        case MASK_OF_BRUTALITY:
                        case FAIRY_BOX:
                        case SPIRIT_S_INVITATION:
                        case METAL_FIEND_TOKEN:
                            if (side == player) {
                                Ov002_QueueCardActivation(
                                        player, slot, COPY(TURN_SIDE.slots[slot].card));
                                if (TURN_SIDE.lifePoints <= Ov002_GetStandbyLifePointCost(id)) {
                                    destroy = 1;
                                } else {
                                    TURN.stepState = 110;
                                    return 0;
                                }
                            }
                            break;
                        case 0x161b:
                            Ov002_QueueCardActivation(
                                    (player ^ row), slot, COPY(rowCards->slots[slot].card));
                            if (!Ov002_CountSpellCountersOf((player ^ row))) {
                                destroy = 1;
                            } else {
                                TURN.stepState = 130;
                                return 0;
                            }
                            break;
                        }
                        if (destroy) {
                            Ov002_DestroySlotByCardId((player ^ row), slot, 0, 0);
                        }
                    }
                }
            }
            TURN.scanIndex = 0;
            TURN.phaseSubstep++;
        }
        TURN.stepState++;
        return 0;
    }
    case 102: {
        for (; TURN.scanIndex < FIELD_SLOT; TURN.scanIndex++) {
            slot = TURN.scanIndex;
            int id, destroy;
            if (TURN_SIDE.slots[slot].card.id && TURN_SIDE.slots[slot].faceUp) {
                id = Ov002_GetSlotCardId(player, slot);
                destroy = 0;
                if (Card_IsMonster(id)) {
                    if (slot < MONSTER_SLOTS) { /* monster slot */
                    } else {
                        continue;
                    }
                } else {
                    if (slot < MONSTER_SLOTS) {
                        continue;
                    }
                }
                {
                    switch (id) {
                    case 0x168c:
                    case 0x168d:
                    case 0x168e:
                    case 0x168f:
                    case 0x1690:
                    case 0x1691:
                    case SKULL_ARCHFIEND_OF_LIGHTNING:
                        if (!Ov002_CountActiveCards(PANDEMONIUM)) {
                            int cost;
                            Ov002_QueueCardActivation(
                                    player, slot, COPY(TURN_SIDE.slots[slot].card));
                            if (TURN_SIDE.lifePoints < Ov002_GetStandbyLifePointCost(id)) {
                                destroy = 1;
                            } else {
                                cost = Ov002_GetStandbyLifePointCost(id);
                                Ov002_QueueLoseLifePointsAsCost(player, cost);
                                if (Ov002_CountEffectiveLinksFromPlayer(
                                            player, TURN.scanIndex, BATTLE_SCARRED, player) &&
                                        DUEL.players[(1 - player) & 1].lifePoints >= cost) {
                                    Ov002_QueueLoseLifePointsAsCost((1 - player), cost);
                                }
                                if (Ov002_CountEffectiveLinksFromPlayer(
                                            player, TURN.scanIndex, BATTLE_SCARRED, (1 - player)) &&
                                        TURN_SIDE.lifePoints >= cost * 2) {
                                    Ov002_QueueLoseLifePointsAsCost(player, cost);
                                }
                            }
                        }
                        break;
                    case DEGENERATE_CIRCUIT:
                        Ov002_QueueCardActivation(player, slot, COPY(TURN_SIDE.slots[slot].card));
                        if (TURN_SIDE.lifePoints < Ov002_GetStandbyLifePointCost(id)) {
                            destroy = 1;
                        } else {
                            Ov002_QueueLoseLifePointsAsCost(
                                    player, Ov002_GetStandbyLifePointCost(id));
                        }
                        break;
                    }
                    if (destroy) {
                        Ov002_DestroySlotByCardId(player, slot, 0, 0);
                        TURN.scanIndex++;
                        return 0;
                    }
                }
            }
        }
        TURN.stepState = 150;
        return 0;
    }
    case 110: {
        int id = Ov002_GetSlotCardId(player, TURN.scanIndex);
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            TURN.dialogResult = 1;
            switch (id) {
            case MIRROR_WALL:
                TURN.dialogResult = TURN_SIDE.lifePoints > 6000;
                break;
            case IMPERIAL_ORDER:
                TURN.dialogResult = Ov002_AiCompareBoards(player) <= 0;
                break;
            case METAL_FIEND_TOKEN:
                TURN.dialogResult = Ov002_AiCompareBoards(player) < 0;
                break;
            }
            {
                u32 flags = FLAGS(PLAYER_OFFSET(player), TURN.scanIndex);
                int active = ACTIVE(PLAYER_OFFSET(player), TURN.scanIndex);
                if (!(active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1))) {
                    TURN.dialogResult = 0;
                }
            }
        } else {
            Ov002_FormatText(costText, 0xe8, Card_GetName(id));
            Ov002_FormatDialogNumber(costPrompt, costText, Ov002_GetStandbyLifePointCost(id));
            Ov002_AskYesNo((int)costPrompt);
        }
        TURN.stepState++;
        return 0;
    }
    case 111:
        if (TURN.dialogResult) {
            Ov002_QueueLoseLifePointsAsCost(player,
                    Ov002_GetStandbyLifePointCost(Ov002_GetSlotCardId(player, TURN.scanIndex)));
        } else {
            Ov002_DestroySlotByCardId(player, TURN.scanIndex, 0, 0);
        }
        TURN.scanIndex++;
        TURN.stepState = 101;
        return 0;
    case 120:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            TURN.dialogResult = 0;
            TURN.stepState++;
            return 0;
        }
        Ov002_FormatText(tributePrompt, 0xe9,
                Card_GetName(Ov002_GetSlotCardId(player, TURN.scanIndex)));
        Ov002_AskYesNo((int)tributePrompt);
        TURN.stepState++;
        return 0;
    case 121:
        if (TURN.dialogResult) {
            TURN.stepState++;
            Ov002_StartKind7LocalSelection(Ov002_FilterStandbyTribute);
            return 0;
        }
        Ov002_DestroySlotByCardId(player, TURN.scanIndex, 0, 0);
        TURN.scanIndex++;
        TURN.stepState = 101;
        return 0;
    case 122:
        if (Ov002_IsTargetPicked()) {
            Ov002_TributeOwnSlot(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex);
            TURN.scanIndex++;
            TURN.stepState = 101;
            return 0;
        }
        TURN.stepState = 120;
        return 0;
    case 130: {
        int side = player ^ TURN.phaseSubstep;
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            TURN.dialogResult = 0;
            TURN.stepState++;
            return 0;
        }
        Ov002_FormatText(counterPrompt, 0xdb,
                Card_GetName(Ov002_GetSlotCardId(side, TURN.scanIndex)));
        Ov002_AskYesNo((int)counterPrompt);
        TURN.stepState++;
        return 0;
    }
    case 131:
        if (TURN.dialogResult) {
            TURN.stepState++;
            Ov002_StartKind7LocalSelection(Ov002_FilterStandbySpellCounter);
            return 0;
        }
        Ov002_DestroySlotByCardId(player ^ TURN.phaseSubstep, TURN.scanIndex, 0, 0);
        TURN.scanIndex++;
        TURN.stepState = 101;
        return 0;
    case 132:
        if (Ov002_IsTargetPicked()) {
            Ov002_QueueChangeCappedCounters(TURN.selectedPlayer, TURN.selectedArea +
                    TURN.selectedIndex, -1);
            TURN.scanIndex++;
            TURN.stepState = 101;
            return 0;
        }
        TURN.stepState = 130;
        return 0;
    case 150:
        TURN.stepState = 200;
        return 0;
    case 200:
        /* The skip path also runs the timer checks. */ {
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                int id = SLOT(player, slot).card.id;
                if (id && SLOT(player, slot).faceUp) {
                    switch (id) {
                    case CASTLE_OF_DARK_ILLUSIONS:
                        Ov002_UpdateCastleOfDarkIllusions(player, slot, skip);
                        break;
                    case VISER_DES:
                        Ov002_UpdateViserDes(player, slot, skip);
                        break;
                    }
                }
            }
            Ov002_UpdatePumpking(player, skip);
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                if (SLOT(player, slot).card.id && SLOT(player, slot).faceUp &&
                        Ov002_CanIncreaseSlotCounter(player, slot)) {
                    switch (SLOT(player, slot).card.id) {
                    case GERM_INFECTION:
                    case STIM_PACK:
                    case SHATTERED_AXE:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        break;
                    case DIFFERENT_DIMENSION_CAPSULE:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (!skip && !((SLOT(player, slot).flags >> 6) & 1) &&
                                Ov002_GetSlotCounterBelowLimit(player, slot) + 1 == 2) {
                            int storedCopy = Ov002_GetSlotEffectValue(
                                    player, slot, DIFFERENT_DIMENSION_CAPSULE);
                            Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
                            Ov002_DestroySlotByCardId(player, slot, 0, 0);
                            Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                                    (u16)((storedCopy & 1) | 0x1e |
                                            (((u32)storedCopy & 0x3ff) << 6)),
                                    (u16)((player & 1) | 0x16 |
                                            ((DUEL.players[player & 1].handCount & 0x3ff) << 6)),
                                    0);
                        }
                        break;
                    case DARK_SNAKE_SYNDROME:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (!skip && !((SLOT(player, slot).flags >> 6) & 1)) {
                            int damage = Ov002_GetSlotCounterBelowLimit(player, slot);
                            Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
                            Ov002_BeginEventGroup();
                            damage = 200 << damage;
                            Ov002_QueueLoseLifePointsByEffect(
                                    player, damage, 0, DARK_SNAKE_SYNDROME);
                            Ov002_QueueLoseLifePointsByEffect(
                                    1 - player, damage, 1, DARK_SNAKE_SYNDROME);
                            Ov002_EndEventGroup();
                        }
                        break;
                    case WAVE_MOTION_CANNON:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        break;
                    case DUST_BARRIER:
                    case SWORDS_OF_CONCEALING_LIGHT:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (!skip && Ov002_GetSlotCounterBelowLimit(player, slot) + 1 == 2) {
                            Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
                            Ov002_DestroySlotByCardId(player, slot, 0, 0);
                        }
                        break;
                    case SEISMIC_SHOCKWAVE:
                        Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        if (!skip && Ov002_GetSlotCounterBelowLimit(player, slot) + 1 == 3) {
                            Ov002_QueueCardActivation(player, slot, COPY(SLOT(player, slot).card));
                            Ov002_DestroySlotByCardId(player, slot, 0, SLOT(player, slot).card.id);
                        }
                        break;
                    case FUTURE_FUSION:
                        if (skip) {
                            Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                        }
                        break;
                    }
                }
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LIGHTFORCE_SWORD)) {
                int next = *(u16 *)(gOv002_Duel_PlayerEffectHead + PLAYER_OFFSET(player));
                if (next) {
                    do {
                        Ov002Node *node = gOv002_Duel_EffectNodes + next;
                        next = node->next;
                        if (node->kind == 1 && node->effectId == LIGHTFORCE_SWORD) {
                            /* Subtract elapsed turns from the duration to display turns left. */
                            int turns = 4 - node->unk2High;
                            Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                                                       DUEL_CMD_UPDATE_COUNTER),
                                    LIGHTFORCE_SWORD, 1, turns);
                            if (!skip && node->parameter == 0) {
                                u32 value = node->value;
                                u32 location = Ov002_FindCard(value);
                                if (((u8)((u16)location >> 8)) == REMOVED) {
                                    Ov002_QueueShowCardEffect(player, LIGHTFORCE_SWORD);
                                    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                                            (u16)(((u8)location & 1) | 0x1e |
                                                    ((value & 0x3ff) << 6)),
                                            (u16)((player & 1) | 0x16 |
                                                    ((TURN_SIDE.handCount & 0x3ff) << 6)),
                                            0);
                                }
                            }
                        }
                    } while (next);
                }
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SEALED_GOLD_COFFER)) {
                int next = *(u16 *)(gOv002_Duel_PlayerEffectHead + PLAYER_OFFSET(player));
                if (next) {
                    do {
                        Ov002Node *node = gOv002_Duel_EffectNodes + next;
                        next = node->next;
                        if (node->kind == 1 && node->effectId == SEALED_GOLD_COFFER) {
                            int turns = 2 - node->unk2High;
                            Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                                                       DUEL_CMD_UPDATE_COUNTER),
                                    SEALED_GOLD_COFFER, 1, turns);
                            if (!skip && node->parameter == 0) {
                                u32 value = node->value;
                                u32 location = Ov002_FindCard(value);
                                if (((u8)((u16)location >> 8)) == REMOVED) {
                                    Ov002_QueueShowCardEffect(player, SEALED_GOLD_COFFER);
                                    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                                            (u16)(((u8)location & 1) | 0x1e |
                                                    ((value & 0x3ff) << 6)),
                                            (u16)((player & 1) | 0x16 |
                                                    ((TURN_SIDE.handCount & 0x3ff) << 6)),
                                            0);
                                    Ov002_QueueHandShuffle(player);
                                }
                            }
                        }
                    } while (next);
                }
            }
            TURN.stepState++;
            return 0;
        }
    default:
        return 1;
    }
}
