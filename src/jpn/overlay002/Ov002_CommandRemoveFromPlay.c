#include "../game/ov002_command.h"
#include "../game/ov002_records.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_stats.h"

extern Ov002CardWord gOv002_MovingCard;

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
        if ((u32)material <= card->moveMarks) {
            material = card->moveMarks;
        }
        card->moveMarks = material;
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
