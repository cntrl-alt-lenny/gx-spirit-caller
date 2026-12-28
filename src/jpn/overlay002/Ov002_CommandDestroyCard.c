#include "../game/ov002_command.h"
#include "game/ov002_screen.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;

extern u32 Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int Card_IsInSet1837_1913_1962_19BF(int card);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_CardHasAttribute(int cardId, int attribute);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int Ov002_FindInDeck(int side, int copy);
extern int Ov002_FindInExtraDeck(int side, int id);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int placement, Ov002CardWord *card);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_SetActiveCardFlag5(int player, int cardId);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Shows the destruction, updates the cards that count it, then takes the card out of its
 * area and places it in the new one; a token can go nowhere (destination 16). A holds the area and
 * the index, B the destination and two four-bit options, C the copy. */
void Ov002_CommandDestroyCard(void) {
    int player = COMMAND_PLAYER;
    int source = COMMAND.a;
    int options = COMMAND.b;
    int removeFromPlay = (u8)options == REMOVED;
    int area = (u8)source;
    int index = (u8)(source >> 8);
    u8 flags = options >> 8;
    int destination = (u8)options;
    int toDeck = destination == DECK || destination == EXTRA_DECK;
    int opposing = (u8)(flags & 15);
    int skipCheck = (u8)((flags & 0xf0) >> 4);
    int copy = COMMAND.c;
    Ov002CardLocation from, to;

    switch (area) {
    case DECK:
        index = Ov002_FindInDeck(player, copy);
        break;
    case EXTRA_DECK:
        index = Ov002_FindInExtraDeck(player, copy);
        break;
    case HAND:
        index = Ov002_FindInHand(player, copy);
        break;
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.step++;
        return;
    case 1: {
        Ov002CardWord *displayCard = Ov002_GetCardWord(player, area, index);
        int displayCopy = ((Ov002CardWord *)Ov002_GetCardWord(player, area, index))->index * 2 +
                displayCard->player;

        if (displayCopy) {
            Ov002_StartScreenCommand(SCREEN_DESTRUCTION, player,
                    (u16)((u8)area | ((u8)index << 8)), toDeck ? 0 : displayCopy);
        } else {
            COMMAND_QUEUE.active = 0;
        }
        COMMAND_QUEUE.step++;
        return;
    }
    case 2:
        if (Ov002_IsScreenCommandBusy(SCREEN_DESTRUCTION)) {
            return;
        }
        if (toDeck) {
            Ov002CardWord *card = Ov002_GetCardWord(player, area, index);

            card->opposingEffect = 0;
            card->destroyed = 0;
            card->battleDestructionMark = 0;
            card->fromEarlierTurn = 0;
            card->marked = 0;
            card->used = 0;
            Ov002_CopyCardWord(&gOv002_MovingCard, card);
        } else {
            Ov002CardWord *card = Ov002_GetCardWord(player, area, index);

            card->opposingEffect = opposing;
            card->destroyed = 1;
            card->battleDestructionMark = 0;
            card->fromEarlierTurn = 0;
            if (skipCheck) {
                card->marked = 0;
            }
            if (removeFromPlay) {
                card->used = 0;
            }
            if (destination == GRAVE && !Card_IsToken(card->id)) {
                if (area < MONSTER_SLOTS && skipCheck == 0 && Card_IsMonster(card->id)) {
                    if (player == card->player) {
                        SLOT(player, PLAYER_EFFECTS).flags |= 0x2000000;
                    }
                    if ((int)Card_GetLevel(card->id) >= 8) {
                        Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                    }
                    Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                    Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
                    if (Ov002_CardHasAttribute(card->id, 4)) {
                        Ov002_SetActiveCardFlag5(player, BACKFIRE);
                    }
                    if (Card_IsInSet1837_1913_1962_19BF(card->id)) {
                        int i = FIRST_BACK_ROW;

                        for (; i < FIELD_SLOT; ++i) {
                            if (Ov002_IsCardActiveAt(player, i, 0x1972)) {
                                Ov002_AppendSlotEffect(player, i, 1, 0x1972, 0);
                            }
                        }
                    }
                }
                Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
                Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
                if (Card_IsMonster(card->id)) {
                    Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
                }
            }
            if (removeFromPlay && !Card_IsToken(card->id)) {
                Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
                Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
            }
            Ov002_CopyCardWord(&gOv002_MovingCard, card);
        }
        if (player == (DUEL_INFO.localPlayer ^ 1) && opposing) {
            Ov002_AddToDuelRecord(13, 1);
            if (area <= LAST_MONSTER_SLOT) {
                Ov002_AddToDuelRecord(14, 1);
            }
            if (removeFromPlay && !Card_IsToken(Ov002_GetRawCardIdAt(player, area, index))) {
                Ov002_AddToDuelRecord(38, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id)) {
                    Ov002_AddToDuelRecord(39, 1);
                }
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(player, area, index);
        from.faceUp = (u16)Ov002_IsCardVisible(player, area, index);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination == DECK ? 0 : 1);
        Ov002_RemoveCardAt(from.player, from.area, index);
        Ov002_PlaceCardAt(to.player, to.area, removeFromPlay ? 0 : to.index, &gOv002_MovingCard);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card) | 0x50000,
                *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 3:
        if (opposing && area + index <= FIELD_SLOT) {
            Ov002_StartScreenCommand(0x4a, player, COMMAND_QUEUE.card.id, 0);
        }
        COMMAND_QUEUE.step++;
        return;
    case 4:
        if (Ov002_IsScreenCommandBusy(0x4a) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
