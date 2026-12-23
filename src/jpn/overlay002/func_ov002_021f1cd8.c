#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short kind:5; unsigned short rest:10; } Card;
typedef struct { char pad[4]; unsigned short low:6; unsigned short value:9; unsigned short high:1; } Info;

extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
int func_ov002_021f1cd8(Card *card, int player, int kind) {
    if (data_ov002_022cf08c.players[player & 1].slots[kind].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[kind].active != 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[kind].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[kind].card.player == ((Info *)card)->value) return 0;
    if (func_ov002_021c1e10(card, player, kind) == 0) return 0;
    return func_ov002_021c1fa4(card, player, kind, 1) != 0;
}
