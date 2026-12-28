#include "../game/ov002_command.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(
        int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_SetActiveCardFlag5(int player, int cardId);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);

/* Moves the card at the source location to the destination and has the screen show the move; a
 * move to the removed cards is not animated. COMMAND.c holds flags. An index that takes area + index past the Field slot selects a saved
 * battle card (see Ov002_GetCardWord). */
void Ov002_CommandMoveCardFromSlot(void) {
    Ov002MoveLocation src, dst;
    int player;
    int index;
    int targetPlayer;
    int targetArea;
    int targetIndex;
    int flags;
    Ov002CardWord *card;
    int area;
    int moveMarks;                  /* command bits 4 and 5 copied to card->unk15 */
    Ov002CardLocation from, to;

    src = COMMAND.source;
    player = src.player;
    area = src.area;
    index = src.index;
    dst = COMMAND.destination;
    targetPlayer = dst.player;
    targetArea = dst.area;
    targetIndex = dst.index;
    flags = COMMAND.c;
    moveMarks = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
    if (area + index <= FIELD_SLOT) {
        area += index;
        index = 0;
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        card = Ov002_GetCardWord(player, area, index);
        card->opposingEffect = (flags & 1) ? 1 : 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->unk15 = moveMarks;
        if (targetArea == GRAVE && !Card_IsToken(card->id)) {
            if (area < MONSTER_SLOTS && !(flags & 8) && Card_IsMonster(card->id)) {
                if (player == targetPlayer) {
                    SLOT(player, PLAYER_EFFECTS).flags |= 0x2000000;
                }
                if ((int)Card_GetLevel(card->id) >= 8) {
                    Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                }
                /* The counters have a byte for each owner of the card. */
                Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
            }
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
            if (Card_IsMonster(card->id)) {
                Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
            }
        }
        switch (targetArea) {
        case HAND:
        case EXTRA_DECK:
        case DECK:
            card->marked = 0;
            card->unk15 = 0;
            card->used = 0;
            break;
        case REMOVED:
            card->used = 0;
            break;
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, card);
        if (player == (DUEL_INFO.localPlayer ^ 1) && (flags & 1)) {
            if (targetArea == REMOVED && !Card_IsToken(card->id)) {
                Ov002_AddToDuelRecord(0x26, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id)) {
                    Ov002_AddToDuelRecord(0x27, 1);
                }
            }
            if (targetArea == HAND) {
                Ov002_AddToDuelRecord(0x2b, 1);
            }
            if (targetArea == DECK) {
                Ov002_AddToDuelRecord(0x2c, 1);
            }
            if (area <= LAST_MONSTER_SLOT && (targetArea == HAND || targetArea == DECK)) {
                Ov002_AddToDuelRecord(0x2a, 1);
            }
        }
        /* A positive index for a pile means its end. */
        switch (targetArea) {
        case DECK:
            if (targetIndex > 0) {
                targetIndex = DUEL.players[targetPlayer & 1].deckCount;
            }
            break;
        case EXTRA_DECK:
            if (targetIndex > 0) {
                targetIndex = DUEL.players[targetPlayer & 1].extraCount;
            }
            break;
        case GRAVE:
            if (targetIndex > 0) {
                targetIndex = DUEL.players[targetPlayer & 1].graveCount;
            }
            break;
        case REMOVED:
            if (targetIndex > 0) {
                targetIndex = DUEL.players[targetPlayer & 1].removedCount;
            }
            break;
        case HAND:
            targetIndex = DUEL.players[targetPlayer & 1].handCount;
            Ov002_SetPlayerFlag(targetPlayer, 2, 1);
            break;
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov002_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        {
            int placement = targetArea == REMOVED ? 0 : to.index;
            if (flags & 0x2040) {
                if (flags & 0x2000) {
                    area = 0xff;
                }
                {
                    /* Where the card came from: position, face, player, and the area. */
                    int previousState =
                            ((from.battlePosition << 2) | (from.faceUp << 1)) | player;
                    unsigned char reservedSlot = area & 15;
                    placement = (u16)(0x40 |
                                      ((unsigned char)((previousState & 15) | (reservedSlot << 4))
                                              << 8));
                }
            }
            Ov002_PlaceCardAt(to.player, to.area, placement, &gOv002_MovingCard);
        }
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card),
                *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
