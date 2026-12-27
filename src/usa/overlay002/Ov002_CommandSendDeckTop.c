#include "../game/ov002_command.h"
#include "game/card_ids.h"

/* Keep the byte address of the first deck card for the original indexed loads. */
#define DECK_TOP(row) ((Ov002CardWord *)((char *)&DUEL + (row) + 0x260))

extern int data_ov002_022cf09c[];
extern Ov002CardWord data_ov002_022cf088;
extern int data_ov002_022cd65c[];
extern int Card_IsMonster(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_SetActiveCardFlag5(int player, int arg);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

enum { REMOVE_ALL = 1, REMOVE_MONSTERS = 2, REMOVE_OWNER_ZERO = 4, REMOVE_OWNER_ONE = 8 };

void Ov002_CommandSendDeckTop(void) {
    int removalMask;
    u16 opposing;
    int copy, removeFromPlay, playerOffset, player, cardId;
    u16 count;
    Ov002CardWord *card;
    Ov002CardLocation from, to;

    player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    removeFromPlay = 0;
    playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    removalMask = COMMAND.b;
    cardId = DECK_TOP(playerOffset)->id;
    copy = DECK_TOP(playerOffset)->index * 2 + DECK_TOP(playerOffset)->player;
    count = COMMAND.a;
    opposing = COMMAND.c;
    if (removalMask & REMOVE_ALL) {
        removeFromPlay = 1;
    }
    if (removalMask & REMOVE_MONSTERS) {
        if (Card_IsMonster(cardId)) {
            removeFromPlay = 1;
        }
    }
    if (removalMask & REMOVE_OWNER_ZERO) {
        if ((copy & 1) == 0) {
            removeFromPlay = 1;
        }
    }
    if (removalMask & REMOVE_OWNER_ONE) {
        if ((copy & 1) == 1) {
            removeFromPlay = 1;
        }
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.remaining = count;
        if (count == 0) {
            COMMAND_QUEUE.active = 0;
        } else {
            COMMAND_QUEUE.step++;
        }
        break;
    case 1:
        if (*(int *)((char *)data_ov002_022cf09c + playerOffset) == 0) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        if (removeFromPlay) {
            card = DECK_TOP((player & 1) * (int)sizeof(Ov002Player));
            Ov002_StartScreenCommand(0x1f, player, DECK, COPY_AT(card));
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x1f)) {
            return;
        }
        card = Ov002_GetCardWord(player, DECK, 0);
        card->fromEarlierTurn = 0;
        card->opposingEffect = opposing;
        if (!removeFromPlay) {
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player * 8));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player * 8));
            if (Card_IsMonster(card->id)) {
                Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
            }
        }
        if (removeFromPlay) {
            Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
            Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        }
        Ov002_CopyCardWord((int *)&data_ov002_022cf088, (int *)card);
        if (player == (data_ov002_022cd65c[1] ^ 1) && opposing) {
            Ov002_AddToDuelRecord(0x29, 1);
            if (removeFromPlay) {
                Ov002_AddToDuelRecord(0x26, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id)) {
                    Ov002_AddToDuelRecord(0x27, 1);
                }
            }
        }
        from.player = player;
        from.area = DECK;
        from.index = 0;
        from.battlePosition = 0;
        from.faceUp = 1;
        to.player = COMMAND_QUEUE.card.player;
        to.area = removeFromPlay ? REMOVED : GRAVE;
        to.index = 1;
        to.battlePosition = 0;
        to.faceUp = 1;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(to.player, to.area, removeFromPlay ? 0 : to.index, &data_ov002_022cf088);
        Ov002_StartScreenCommand(0x18, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (--COMMAND_QUEUE.remaining) {
            COMMAND_QUEUE.step--;
        } else {
            COMMAND_QUEUE.step++;
        }
        break;
    default:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
