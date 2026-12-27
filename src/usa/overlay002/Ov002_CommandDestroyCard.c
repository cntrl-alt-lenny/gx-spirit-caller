#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern Ov002CardWord data_ov002_022cf088;

extern int data_ov002_022cd65c[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern int func_0202efa8(int card);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_CardHasAttribute(int a, int b);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int Ov002_FindInDeck(int side, int copy);
extern int Ov002_FindInExtraDeck(int side, int id);
extern int Ov002_FindInHand(unsigned int a, unsigned int b);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern int Ov002_IsCardActiveAt(int player, int slot, int id);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2);
extern void Ov002_SetActiveCardFlag5(int player, int arg);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* A holds area and index. The high byte of B contains two four-bit options. */
void Ov002_CommandDestroyCard(void) {
    int side = COMMAND_PLAYER;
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
        index = Ov002_FindInDeck(side, copy);
        break;
    case EXTRA_DECK:
        index = Ov002_FindInExtraDeck(side, copy);
        break;
    case HAND:
        index = Ov002_FindInHand(side, copy);
        break;
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.step++;
        return;
    case 1: {
        Ov002CardWord *displayCard = Ov002_GetCardWord(side, area, index);
        int displayCopy = ((Ov002CardWord *)Ov002_GetCardWord(side, area, index))->index * 2 +
                          displayCard->player;
        if (displayCopy) {
            Ov002_StartScreenCommand(
                    0x1d, side, (u16)((u8)area | ((u8)index << 8)), toDeck ? 0 : displayCopy);
        } else {
            COMMAND_QUEUE.active = 0;
        }
        COMMAND_QUEUE.step++;
        return;
    }
    case 2:
        if (Ov002_IsScreenCommandBusy(0x1d)) {
            return;
        }
        if (toDeck) {
            Ov002CardWord *card = Ov002_GetCardWord(side, area, index);
            card->opposingEffect = 0;
            card->destroyed = 0;
            card->battleDestructionMark = 0;
            card->fromEarlierTurn = 0;
            card->marked = 0;
            card->used = 0;
            Ov002_CopyCardWord((int *)&data_ov002_022cf088, (int *)card);
        } else {
            Ov002CardWord *card = Ov002_GetCardWord(side, area, index);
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
                if (area < 5 && skipCheck == 0 && Card_IsMonster(card->id)) {
                    if (side == card->player) {
                        SLOT(side, PLAYER_EFFECTS).flags |= 0x2000000;
                    }
                    if ((int)Card_GetLevel(card->id) >= 8) {
                        Ov002_AppendSlotEffect(side, PLAYER_EFFECTS, 1, 0x165a, 0);
                    }
                    Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                    Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
                    if (Ov002_CardHasAttribute(card->id, 4)) {
                        Ov002_SetActiveCardFlag5(side, BACKFIRE);
                    }
                    if (func_0202efa8(card->id)) {
                        int i = 5;
                        for (; i < 10; ++i) {
                            if (Ov002_IsCardActiveAt(side, i, 0x1972)) {
                                Ov002_AppendSlotEffect(side, i, 1, 0x1972, 0);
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
            Ov002_CopyCardWord((int *)&data_ov002_022cf088, (int *)card);
        }
        if (side == (data_ov002_022cd65c[1] ^ 1) && opposing) {
            Ov002_AddToDuelRecord(13, 1);
            if (area <= 4) {
                Ov002_AddToDuelRecord(14, 1);
            }
            if (removeFromPlay && !Card_IsToken(Ov002_GetRawCardIdAt(side, area, index))) {
                Ov002_AddToDuelRecord(0x26, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id)) {
                    Ov002_AddToDuelRecord(0x27, 1);
                }
            }
        }
        from.player = (u16)side;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(side, area, index);
        from.faceUp = (u16)func_ov002_021c97ac(side, area, index);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination == DECK ? 0 : 1);
        Ov002_RemoveCardAt(from.player, from.area, index);
        Ov002_PlaceCardAt(to.player, to.area, removeFromPlay ? 0 : to.index, &data_ov002_022cf088);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)func_ov002_021c97ac(to.player, to.area, to.index);
        Ov002_StartScreenCommand(
                0x18, (u16)COPY(COMMAND_QUEUE.card) | 0x50000, *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 3:
        if (opposing && area + index <= FIELD_SLOT) {
            Ov002_StartScreenCommand(0x4a, side, COMMAND_QUEUE.card.id, 0);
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
