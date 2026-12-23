#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct {
    unsigned short f0;
    unsigned short flag0:1;
    unsigned short field:5;
    unsigned short :10;
} Card021c1e44;

extern char data_ov002_022cd314[];
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
int func_ov002_021ef3d8(Card *card, int side, int slot) {
    if (side == card->side) return 0;
    if (slot >= 5) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return 0;
    if (*(int *)data_ov002_022cd314 != side || *(int *)(data_ov002_022cd314 + 0x1c) != slot) return 0;
    if (func_ov002_021c1e10(card, side, slot) == 0) return 0;
    return func_ov002_021c1d64((Card021c1e44 *)card, side, slot) == 0;
}
