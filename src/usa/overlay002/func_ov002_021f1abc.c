#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { char pad[4]; unsigned short low:6; unsigned short value:9; unsigned short high:1; } Info;
extern int Ov002_GetSlotCardId(int, int);
extern int Card_IsMonster(int x);
extern int Card_GetMaxCounters(int x);
extern int func_ov002_021b9d20(int arg0, int arg1);
extern int func_ov002_021c1e10(Card *card, int side, int slot);

int func_ov002_021f1abc(Card *card, int player, int kind) {
    int who = Ov002_GetSlotCardId(player, kind);
    Ov002CardWord *row;
    int a, b;
    if (who == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[kind].active == 0) return 0;
    row = &data_ov002_022cf08c.players[player & 1].slots[kind].card;
    if (row->index * 2 + row->player == ((Info *)card)->value) return 0;
    if (func_ov002_021c1e10(card, player, kind) == 0) return 0;
    if (Card_IsMonster(who)) { if (kind >= 5) return 0; }
    if (!Card_IsMonster(who)) { if (kind < 5) return 0; }
    if ((data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 6) & 1) return 0;
    a = func_ov002_021b9d20(player, kind);
    b = Card_GetMaxCounters(who);
    return a < b ? 1 : 0;
}
