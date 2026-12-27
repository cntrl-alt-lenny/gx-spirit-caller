#include "../game/ov002_command.h"

extern char data_ov002_022cf0a0[], data_ov002_022cf0a8[], data_ov002_022cf098[];
extern Ov002CardWord data_ov002_022cf088;
extern int data_ov002_022cd65c[];
extern int Card_IsMonster(int id);

extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern u32 Ov002_FindCard(int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(u32 a, u32 b);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2);
extern void Ov002_SetActiveCardFlag5(int player, int arg);
extern void Ov002_MoveGraveCopyToEnd(int player, u16 id);
extern void Ov002_MoveRemovedCopyToEnd(int player, u16 id);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandMoveCopyToSlot(void) {
    Ov002MoveLocation src = COMMAND.source;
    int player = src.player;
    int area = src.area;
    int copy = src.index;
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
            if (*(u32 *)(data_ov002_022cf0a0 + (player & 1) * (int)sizeof(Ov002Player)) - 1 !=
                    Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (*(u32 *)(data_ov002_022cf0a8 + (player & 1) * (int)sizeof(Ov002Player)) - 1 !=
                    Ov002_FindInRemoved(player, copy)) {
                Ov002_MoveRemovedCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16)) {
            return;
        }
        card = Ov002_GetCardWord(player, area, index);
        card->opposingEffect = 0;
        card->destroyed = 0;
        card->battleDestructionMark = 0;
        card->fromEarlierTurn = 0;
        card->used = 0;
        Ov002_CopyCardWord((int *)&data_ov002_022cf088, (const int *)card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)func_ov002_021c97ac(from.player, from.area, from.index);
        to.player = (u16)targetPlayer;
        to.area = (u16)(targetArea + targetIndex);
        to.index = 0;
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(to.player, to.area,
                (u16)((unsigned char)faceUp | ((unsigned char)battlePosition << 8)),
                &data_ov002_022cf088);
        Ov002_StartScreenCommand(0x18, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
        if (targetPlayer == data_ov002_022cd65c[1] && faceUp == 0 && targetArea >= 5 &&
                targetArea <= FIELD_SLOT) {
            Ov002_AddToDuelRecord(0x1d, 1);
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
