#include "../game/ov002_command.h"
#include "../game/ov002_records.h"
#include "game/ov002_screen.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;

extern int Card_IsMonster(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern s32 Ov002_FindInRemoved(u32 player, u32 copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int arg0, int kind, int v, Ov002CardWord *p);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_SetActiveCardFlag5(int player, int cardId);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* The source names the copy in place of an index. A card in the graveyard or among the removed
 * cards first moves to the end of its pile. The command ends if the copy is no longer there. */
void Ov002_CommandMoveCopy(void) {
    Ov002MoveLocation src = COMMAND.source;
    int player = src.player;
    int area = src.area;
    u32 copy = src.index;
    u32 location = Ov002_FindCard(copy);
    Ov002MoveLocation dst = COMMAND.destination;
    int index = (u16)(location >> 16);
    int targetPlayer = dst.player;
    int targetArea = dst.area;
    int targetIndex = dst.index;
    u16 flags = COMMAND.c;
    Ov002CardLocation from, to;
    Ov002CardWord *card;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (DUEL.players[player & 1].graveCount - 1 != Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (DUEL.players[player & 1].removedCount - 1 != Ov002_FindInRemoved(player, copy)) {
                Ov002_MoveRemovedCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_REORDER_PILE)) {
            return;
        }
        if ((location & 0xff) != player || (((u16)location >> 8) & 0xff) != area) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        card = Ov002_GetCardWord(player, area, index);
        card->opposingEffect = (flags & 1) ? 1 : 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if (area == HAND) {
            card->unk15 = (((flags & 0x20) ? 1 : 0) << 1) | ((flags & 0x10) ? 1 : 0);
        }
        switch (targetArea) {
        case HAND:
        case EXTRA_DECK:
        case DECK:
            card->marked = 0;
            card->unk15 = 0;
            card->used = 0;
            break;
        }
        if (targetArea == GRAVE && area != REMOVED) {
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
            if (Card_IsMonster(card->id)) {
                Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
            }
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, card);
        if (targetArea == HAND) {
            targetIndex = DUEL.players[targetPlayer & 1].handCount;
        }
        if (player == (DUEL_INFO.localPlayer ^ 1) && (flags & 1)) {
            if (targetArea == REMOVED) {
                Ov002_AddToDuelRecord(0x26, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id) && !(flags & 0x80)) {
                    Ov002_AddToDuelRecord(0x27, 1);
                }
            }
            if (area == HAND) {
                Ov002_AddToDuelRecord(0x28, 1);
            }
        }
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov002_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)targetArea;
        to.index = (u16)targetIndex;
        Ov002_RemoveCardAt(from.player, from.area, index);
        {
            int placement = targetArea == REMOVED ? 0 : to.index;
            if (flags & 0x80) {
                placement = 0x80;
            }
            Ov002_PlaceCardAt(to.player, to.area, placement, &gOv002_MovingCard);
        }
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from,
                *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(-1)) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    }
}
