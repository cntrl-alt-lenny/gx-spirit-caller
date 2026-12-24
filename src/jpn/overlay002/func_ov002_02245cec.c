#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 pad:6, index:9, last:1; u16 extra[7]; u32 value; } Card;

extern char data_ov002_022cf098[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_ov002_021fbe84(int player, int side, int slot, Card *other);
extern int func_ov002_021fbfd8(int player, int index, Card *other);
extern int func_ov002_022450d0(int side, int card);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
int func_ov002_02245cec(int player, int flag) {
    int side, slot, id;
    Ov002CardWord *card;
    Ov002Player *p;
    unsigned i;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 10; slot++) {
            id = Ov002_GetSlotCardId(side, slot);
            if (id && func_ov002_021fbe84(player, side, slot, 0)) {
                if (!flag || func_ov002_022450d0(player, id)) return 1;
            }
        }
    }
    i = 0;
    if (i < *(unsigned *)(data_ov002_022cf098 + (player & 1) * 0x868)) {
        p = &data_ov002_022cf08c.players[player & 1];
        card = p->hand;
        do {
            id = card->id;
            if (func_ov002_021fbfd8(player, i, 0)) {
                if (!flag || func_ov002_022450d0(player, id)) return 1;
            }
            i++;
            card++;
        } while (i < p->handCount);
    }
    return Ov002_CountListableCards(player, 0xfffe, 14) != 0;
}
