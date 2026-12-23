#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; unsigned short pad[4]; unsigned short count; } Card;

extern int func_ov002_021c1ef0(Card *card, int side, int slot);
extern int func_ov002_021c84e0(int player, int slot);
/* Original caller supplies only r0-r1 to the four-parameter thunk. */
extern int func_ov002_021b9ea4();
extern int func_ov002_021c1a2c(int side, int slot, int id);
extern int func_ov002_022536e8(void *self, int arg1, int arg2);
int func_ov002_021f2478(Card *card, int side, int slot) {
    unsigned int i;
    if (slot >= 5) return 0;
    if (side == card->side) return 0;
    if (data_ov002_022cf16c.players[side & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf16c.players[side & 1].slots[slot].active == 0) return 0;
    if (func_ov002_021c1ef0(card, side, slot) == 0) return 0;
    switch (card->id) {
    case 0x17b0:
        return func_ov002_021c84e0(side, slot) > 1;
    case 0x192b:
        card->count = func_ov002_021c84e0(side, slot);
        i = 0;
        if (i < data_ov002_022cf16c.players[card->side & 1].handCount) {
            do {
                if (func_ov002_022536e8(card->side, card->id, i) != 0) return 1;
                i++;
            } while (i < data_ov002_022cf16c.players[card->side & 1].handCount);
        }
        return 0;
    case 0x1a9c:
        if (func_ov002_021b9ea4(side, slot) == 0) return 0;
        return func_ov002_021c1a2c(side, slot, card->id) != 0;
    }
    return 1;
}
