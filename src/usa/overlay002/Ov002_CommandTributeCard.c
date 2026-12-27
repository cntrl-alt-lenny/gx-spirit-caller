#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int data_ov002_022cd65c[];
extern Ov002CardWord data_ov002_022cf088;
extern char data_ov002_022cf1a8[];
extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Card_IsToken(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern unsigned int Ov002_FindCard(int copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2);
extern void Ov002_SetActiveCardFlag5(int player, int arg);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandTributeCard(void) {
    int player = COMMAND_PLAYER;
    int area = COMMAND.a;
    int destination = COMMAND.b;
    int copy = COMMAND.c;
    int index = (u16)(Ov002_FindCard(copy) >> 16);
    Ov002CardWord *card;
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (Ov002_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        Ov002_StartScreenCommand(0x2a, player, area, copy);
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.scratch = 0;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2a) != 0) {
            return;
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        card = Ov002_GetCardWord(player, area, index);
        card->fromEarlierTurn = 0;
        card->battleDestructionMark = 0;
        card->destroyed = 0;
        card->opposingEffect = 0;
        if (destination == REMOVED) {
            card->used = 0;
        }
        if (destination == GRAVE && Card_IsToken(card->id) == 0) {
            if (area < 5 && destination == GRAVE && Card_IsMonster(card->id) != 0) {
                if (player == card->player) {
                    *(unsigned int *)(data_ov002_022cf1a8 +
                                      (player & 1) * (int)sizeof(Ov002Player)) |= 0x2000000;
                }
                if ((int)Card_GetLevel(card->id) >= 8) {
                    Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                }
                Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
            }
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
            if (Card_IsMonster(card->id) != 0) {
                Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
            }
        }
        if (destination == REMOVED && Card_IsToken(card->id) == 0) {
            Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
            Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        }
        if (player == data_ov002_022cd65c[1]) {
            Ov002_AddToDuelRecord(0x1e, 1);
        }
        Ov002_CopyCardWord((int *)&data_ov002_022cf088, (const int *)card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)func_ov002_021c97ac(from.player, from.area, from.index);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination != DECK);
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(
                to.player, to.area, destination == REMOVED ? 0 : to.index, &data_ov002_022cf088);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)func_ov002_021c97ac(to.player, to.area, to.index);
        Ov002_StartScreenCommand(
                0x18, 0x80000 | (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    default:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
