#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { char pad[4]; unsigned short low:6; unsigned short value:9; unsigned short high:1; } Info;
extern int func_ov002_021b9ecc(int, int);
extern int func_0202e234(int x);
extern int func_020310d8(int x);
extern int func_ov002_021b9e00(int arg0, int arg1);
extern int func_ov002_021c1ef0(Card *card, int side, int slot);

int func_ov002_021f1bac(Card *card, int player, int kind) {
    int who = func_ov002_021b9ecc(player, kind);
    Ov002CardWord *row;
    int a, b;
    if (who == 0) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[kind].active == 0) return 0;
    row = &data_ov002_022cf16c.players[player & 1].slots[kind].card;
    if (row->index * 2 + row->player == ((Info *)card)->value) return 0;
    if (func_ov002_021c1ef0(card, player, kind) == 0) return 0;
    if (func_0202e234(who)) { if (kind >= 5) return 0; }
    if (!func_0202e234(who)) { if (kind < 5) return 0; }
    if ((data_ov002_022cf16c.players[player & 1].slots[kind].flags >> 6) & 1) return 0;
    a = func_ov002_021b9e00(player, kind);
    b = func_020310d8(who);
    return a < b ? 1 : 0;
}
