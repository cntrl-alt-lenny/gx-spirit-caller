#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int data_ov002_022cd65c[];

extern int data_ov002_022cf088;
extern int Card_IsMonster(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int Ov002_FindCard(int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2);
extern void Ov002_MoveGraveCopyToEnd(int player, int id);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandRemoveFromPlay(void) {
    int flags, opposing, side, index, mode, area, copy;

    side = COMMAND_PLAYER;
    area = COMMAND.a & 0xff;
    copy = COMMAND.c;

    Ov002CardLocation src, dst;
    Ov002CardWord *card;
    int displayCopy, placement, packed;
    if (area <= FIELD_SLOT) {
        index = (COMMAND.a >> 8) & 0xff;
    } else {
        index = (u16)((u32)Ov002_FindCard(copy) >> 16);
    }
    flags = COMMAND.b;
    mode = (flags & 0x30) != 0;
    opposing = flags & 1;
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE &&
                DUEL.players[side & 1].graveCount - 1 != Ov002_FindInGrave(side, copy)) {
            Ov002_MoveGraveCopyToEnd(side, (u16)copy);
            Ov002_StartScreenCommand(0x16, side, area, copy);
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        card = Ov002_GetCardWord(side, area, index);
        displayCopy =
                ((Ov002CardWord *)Ov002_GetCardWord(side, area, index))->index * 2 + card->player;
        if (displayCopy != 0) {
            Ov002_StartScreenCommand(0x1f, side,
                    (u16)((unsigned char)area | ((unsigned char)index << 8)), displayCopy);
        } else {
            COMMAND_QUEUE.active = 0;
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x1f) != 0) {
            return;
        }
        card = Ov002_GetCardWord(side, area, index);
        card->opposingEffect = opposing;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        if ((u32)mode <= card->unk15) {
            mode = card->unk15;
        }
        card->unk15 = mode;
        card->used = 0;
        Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
        Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        Ov002_CopyCardWord(&data_ov002_022cf088, (int *)card);
        if (side == (data_ov002_022cd65c[1] ^ 1) && opposing != 0) {
            Ov002_AddToDuelRecord(0x26, 1);
            if (Card_IsMonster(COMMAND_QUEUE.card.id) != 0) {
                Ov002_AddToDuelRecord(0x27, 1);
            }
        }
        src.player = (u16)side;
        src.area = (u16)area;
        src.index = (u16)index;
        src.battlePosition = (u16)Ov002_GetBattlePositionAt(side, area, index);
        src.faceUp = (u16)func_ov002_021c97ac(side, area, index);
        dst.player = (u16)COMMAND_QUEUE.card.player;
        dst.area = REMOVED;
        dst.index = (u16)DUEL.players[dst.player & 1].removedCount;
        Ov002_RemoveCardAt(src.player, src.area, index);
        placement = 0;
        if (flags & 0x80) {
            placement = 0x80;
        }
        if (flags & 0x2040) {
            int slot = (flags & 0x2000) ? 0xff : area;
            packed = side | ((src.battlePosition << 2) | (src.faceUp << 1));
            placement =
                    (u16)(0x40 | ((unsigned char)((packed & 15) | ((unsigned char)(slot & 15) << 4))
                                         << 8));
        }
        Ov002_PlaceCardAt(dst.player, dst.area, placement, (Ov002CardWord *)&data_ov002_022cf088);
        dst.battlePosition = (u16)Ov002_GetBattlePositionAt(dst.player, dst.area, dst.index);
        dst.faceUp = (u16)func_ov002_021c97ac(dst.player, dst.area, dst.index);
        Ov002_StartScreenCommand(0x18, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&src, *(u16 *)&dst);
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (opposing != 0 && area + index <= FIELD_SLOT) {
            Ov002_StartScreenCommand(0x4a, side, COPY(COMMAND_QUEUE.card), 0);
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
