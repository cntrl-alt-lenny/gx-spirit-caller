#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { unsigned short f0; unsigned short flag0:1; unsigned short field:5; unsigned short :10; } Card021c1e44;

extern int Card_IsToken(int id);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
int Ov002_FitsSlotOpposingFaceUpNonTokenTarget(Card *card, int side, int index) {
    int id = data_ov002_022cf08c.players[side & 1].slots[index].card.id;
    if (id == 0) return 0;
    if (index >= 5) return 0;
    if (side == card->side) return 0;
    if (Card_IsToken(id) != 0) return 0;
    if (func_ov002_021c1e10(card, side, index) == 0) return 0;
    if (func_ov002_021c1d64((Card021c1e44 *)card, side, index) != 0) return 0;
    return data_ov002_022cf08c.players[side & 1].slots[index].active != 0;
}
