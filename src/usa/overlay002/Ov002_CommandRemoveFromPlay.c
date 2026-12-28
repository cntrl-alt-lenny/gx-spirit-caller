#include "../game/ov002_command.h"
#include "../game/ov002_records.h"
#include "game/ov002_screen.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;
extern int Card_IsMonster(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
/* The definition takes the last three as one structure. */
extern int Ov002_StartScreenCommand(int command, int a, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* COMMAND.a holds the area, and for one on the field above it the index; with 0xff there
 * Ov002_GetCardWord gives the card saved for the battle.
 * COMMAND.b holds flags: bit 0 for a card effect of the opponent. COMMAND.c is the copy. */
void Ov002_CommandRemoveFromPlay(void) {
    int flags, opposing, player, index, material, area, copy;

    player = COMMAND_PLAYER;
    area = COMMAND.a & 0xff;
    copy = COMMAND.c;

    Ov002CardLocation from, to;
    Ov002CardWord *card;
    int displayCopy, removedValue, position;
    if (area <= FIELD_SLOT) {
        index = (COMMAND.a >> 8) & 0xff;
    } else {
        index = (u16)(Ov002_FindCard(copy) >> 16);
    }
    flags = COMMAND.b;
    material = (flags & 0x30) != 0;
    opposing = flags & 1;
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE &&
                DUEL.players[player & 1].graveCount - 1 != Ov002_FindInGrave(player, copy)) {
            Ov002_MoveGraveCopyToEnd(player, (u16)copy);
            Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_REORDER_PILE) != 0) {
            return;
        }
        card = Ov002_GetCardWord(player, area, index);
        displayCopy =
                ((Ov002CardWord *)Ov002_GetCardWord(player, area, index))->index * 2 + card->player;
        if (displayCopy != 0) {
            Ov002_StartScreenCommand(SCREEN_REMOVAL, player,
                    (u16)((u8)area | ((u8)index << 8)), displayCopy);
        } else {
            COMMAND_QUEUE.active = 0;
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(SCREEN_REMOVAL) != 0) {
            return;
        }
        card = Ov002_GetCardWord(player, area, index);
        card->opposingEffect = opposing;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if ((u32)material <= card->unk15) {
            material = card->unk15;
        }
        card->unk15 = material;
        card->used = 0;
        Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
        Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        Ov002_CopyCardWord(&gOv002_MovingCard, card);
        if (player == (DUEL_INFO.localPlayer ^ 1) && opposing != 0) {
            Ov002_AddToDuelRecord(0x26, 1);
            if (Card_IsMonster(COMMAND_QUEUE.card.id) != 0) {
                Ov002_AddToDuelRecord(0x27, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(player, area, index);
        from.faceUp = (u16)Ov002_IsCardVisible(player, area, index);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = REMOVED;
        to.index = (u16)DUEL.players[to.player & 1].removedCount;
        Ov002_RemoveCardAt(from.player, from.area, index);
        removedValue = 0;
        if (flags & 0x80) {
            removedValue = 0x80;
        }
        if (flags & 0x2040) {
            /* Remember the player, face up, battle position and area (15 with flag 0x2000). */
            int slot = (flags & 0x2000) ? 0xff : area;
            position = player | ((from.battlePosition << 2) | (from.faceUp << 1));
            removedValue = (u16)(0x40 | ((u8)((position & 15) | ((u8)(slot & 15) << 4)) << 8));
        }
        Ov002_PlaceCardAt(to.player, to.area, removedValue, &gOv002_MovingCard);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from,
                *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (opposing != 0 && area + index <= FIELD_SLOT) {
            Ov002_StartScreenCommand(0x4a, player, COPY(COMMAND_QUEUE.card), 0);
        }
        COMMAND_QUEUE.step++;
        break;
    case 4:
        if (Ov002_IsScreenCommandBusy(0x4a) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
