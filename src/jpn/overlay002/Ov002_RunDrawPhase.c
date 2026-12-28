#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasCurrentTurnEffectValue(int player, int slot, int effectId, int value);
extern int Ov002_GetCurrentTurnEffectValue(int player, int slot, int effectId);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueDrawCards(int player, int count, int reason);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_IsLockedByYataGarasu(int a);

/* Trigger words of cards that are not in a slot: category 2, with the area in place of the slot. */
#define OFF_FIELD_TRIGGER_BITS(event, area) (((event) << 25) | (2 << 21) | ((area) << 16))
enum { ACTION_DRAW = 12 };                      /* DUEL.selectedAction */

/* The steps of the Draw Phase. Steps 7 and 8 repeat until no chain comes. Returns 1 when the phase
 * is over or skipped. */
int Ov002_RunDrawPhase(void) {
    int player = DUEL.turnPlayer;
    u32 flags = SLOT(player, PLAYER_EFFECTS).flags;
    int skipTurn = (flags >> 24) & 1;
    int blockedOrGraveIndex;                    /* step 0: the draw is skipped; step 3: an index */
    int skipDraw;
    int copy;
    Ov002Player *row;
    u32 trigger;

    if ((flags & 1) || skipTurn) {
        blockedOrGraveIndex = 1;
    } else {
        blockedOrGraveIndex = 0;
    }
    switch (DUEL.stepState) {
    case 0:
        skipDraw = blockedOrGraveIndex | Ov002_SlotHasEffect(player, PLAYER_EFFECTS, YATA_GARASU);
        if (skipDraw | Ov002_SlotHasEffect(player, PLAYER_EFFECTS, RECKLESS_GREED)) {
            if (PLAYER_TYPE[player] == COMPUTER_PLAYER && Ov002_IsLockedByYataGarasu(player)) {
                Ov002_QueueCommand(
                        (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_LOSE_DUEL), 5, 0, 0);
            } else if (skipTurn) {
                Ov002_ShowPrompt(player, 0x132);
            } else {
                Ov002_ShowPrompt(player, 0x133);
            }
            Ov002_QueueSetPlayerFlag(player, 0, 0);
            return 1;
        }
        Ov002_QueueCommand(
                (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ENTER_DRAW_PHASE), 0, 0, 0);
        Ov002_QueueCommand(
                (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_HIGHLIGHT_CARD), DECK, 0, 0);
        DUEL.stepState++;
        return 0;
    case 1: {
        int side, handIndex, pass;
        if (DUEL.players[player & 1].handCount == 0 &&
                Ov002_CountActiveCardsOf(player, 0x1911, -1)) {
            Ov002_AddPlayerEffect(player, 0x1911, 1, 0);
        }
        for (pass = 0; pass < 2; pass++) {
            side = player ^ (pass == 0 ? 1 : 0);
            if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, 0x1504)) {
                Ov002_QueueShowCardEffect(1 - side, 0x1504);
                Ov002_BeginEventGroup();
                for (handIndex = DUEL.players[side & 1].handCount - 1; handIndex >= 0;
                        handIndex--) {
                    Ov002_DiscardHandCard(side, handIndex, 1);
                }
                Ov002_EndEventGroup();
            }
        }
        DUEL.stepState++;
        return 0;
    }
    case 2:
        copy = Ov002_GetCurrentTurnEffectValue(player, PLAYER_EFFECTS, 0x14fd);
        if (copy >= 0) {
            Ov002_TryTriggerEffect((((u32)player << 31) & 0x80000000) |
                            (OFF_FIELD_TRIGGER_BITS(EVENT_DRAW, NO_EFFECT_SLOT) | 0x14fd),
                    (u16)copy, 0);
            Ov002_QueueUpdateEffectNodeToClear(player, PLAYER_EFFECTS, 0x14fd, copy);
            return 0;
        }
        if (Ov002_SlotHasCurrentTurnEffectValue(player, PLAYER_EFFECTS, PENALTY_GAME, 0)) {
            Ov002_QueueShowCardEffect(1 - player, PENALTY_GAME);
            DUEL.stepState = 7;
            return 0;
        }
        DUEL.stepState++;
    case 3: {
        int slot;
        Ov002Slot *card, *otherEntry;
        Ov002CardWord *graveCard;
        int otherSlot;
        if (DUEL.players[player & 1].deckCount) {
            row = &DUEL.players[player & 1];
            trigger = ((u32)player << 31) & 0x80000000;
            for (slot = 0, card = row->slots; slot <= LAST_MONSTER_SLOT; slot++, card++) {
                if (Ov002_IsCardActiveAt(player, slot, 0x14c4)) {
                    Ov002_TryTriggerEffect(
                            trigger | TRIGGER_BITS(0) | (((u32)slot << 16) & 0x1f0000) | 0x14c4,
                            (u16)(COPY(card->card)), 0);
                }
            }
            for (otherSlot = 0, otherEntry = row->slots; otherSlot <= LAST_MONSTER_SLOT;
                    otherSlot++, otherEntry++) {
                if (Ov002_IsCardActiveAt(player, otherSlot, 0x1a97)) {
                    Ov002_TryTriggerEffect(
                            trigger | TRIGGER_BITS(0) | (((u32)otherSlot << 16) & 0x1f0000) | 0x1a97,
                            (u16)(COPY(otherEntry->card)), 0);
                }
            }
            blockedOrGraveIndex = DUEL.players[player & 1].graveCount - 1;
            if (blockedOrGraveIndex >= 0) {
                graveCard = &row->grave[blockedOrGraveIndex];
                trigger |= OFF_FIELD_TRIGGER_BITS(0, GRAVE) | MAGICAL_BLAST;
                do {
                    if (graveCard->id == MAGICAL_BLAST) {
                        Ov002_TryTriggerEffect(trigger, (u16)(COPY_AT(graveCard)), 0);
                    }
                    graveCard--;
                } while (--blockedOrGraveIndex >= 0);
            }
        }
        DUEL.stepState++;
        return 0;
    }
    case 4:
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x14c4)) {
            DUEL.stepState += 3;
        } else if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            DUEL.stepState += 2;
        } else {
            Ov002_StartLocalSelection(1);
            DUEL.stepState++;
        }
        return 0;
    case 5:
        if (DUEL.selectionDone) {
            if (DUEL.selectedAction == ACTION_DRAW) {
                DUEL.stepState++;
                return 0;
            }
            DUEL.actionRunning = 1;
            DUEL.stepState--;
            return 0;
        }
        DUEL.stepState--;
        return 0;
    case 6:
        Ov002_QueueDrawCards(player, 1, 0);
        DUEL.stepState++;
        return 0;
    case 7:
        Ov002_RecordEvent(EVENT_DRAW, 0);
        EFFECTS.chainLength = 0;
        DUEL.stepState++;
        return 0;
    case 8:
        if (EFFECTS.chainLength) {
            DUEL.stepState--;
            return 0;
        }
        DUEL.stepState++;
        return 0;
    }
    return 1;
}
