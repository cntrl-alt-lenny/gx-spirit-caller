#include "../game/ov002_command.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_turn.h"

extern char gOv002_Duel_GraveCount[], gOv002_Duel_RemovedCounts[];
extern Ov002CardWord gOv002_MovingCard;
extern int Card_IsMonster(int id);

extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(u32 player, u32 copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 copy);
extern void Ov002_AddToActiveCardCounters(int player, int cardId, int amount);
extern void Ov002_SetActiveCardFlag5(int player, int cardId);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_IsScreenCommandBusy(int screen);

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
            if (*(u32 *)(gOv002_Duel_GraveCount + (player & 1) * (int)sizeof(Ov002Player)) - 1 !=
                    Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(SCREEN_REORDER_PILE, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (*(u32 *)(gOv002_Duel_RemovedCounts + (player & 1) * (int)sizeof(Ov002Player)) - 1 !=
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
