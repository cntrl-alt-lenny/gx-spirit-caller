#include "../game/ov002_command.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_records.h"
#include "../game/ov002_slot_stats.h"

extern Ov002CardWord gOv002_MovingCard;

/* Moves a card copy to a slot. A Graveyard or removed card is first brought to the top of its
 * pile. */
void Ov002_CommandMoveCopyToSlot(void) {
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
    int faceUp = flags & 0xff;
    int battlePosition = (flags >> 8) & 0xff;
    Ov002CardLocation from, to;
    Ov002CardWord *card;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (gOv002_Duel.players[player & 1].graveCount - 1 !=
                    Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (gOv002_Duel.players[player & 1].removedCount - 1 !=
                    Ov002_FindInRemoved(player, copy)) {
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
        card = Ov002_GetCardWord(player, area, index);
        card->opposingEffect = 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->used = 0;
        Ov002_CopyCardWord(&gOv002_MovingCard, card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov002_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)(targetArea + targetIndex);
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(to.player, to.area,
                (u16)((unsigned char)faceUp | ((unsigned char)battlePosition << 8)),
                &gOv002_MovingCard);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, (u16)COPY(COMMAND_QUEUE.card),
                *(u16 *)&from, *(u16 *)&to);
        if (targetPlayer == DUEL_INFO.localPlayer && faceUp == 0 &&
                targetArea >= FIRST_BACK_ROW && targetArea <= FIELD_SLOT) {
            Ov002_AddToDuelRecord(0x1d, 1);
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
