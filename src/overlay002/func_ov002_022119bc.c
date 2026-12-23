#include "game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct { int side; int pos; int f8; int packed; int pad[7]; int flag; int tail[2]; } Entry;

extern Entry data_ov002_022cd420[];

extern int func_ov002_021df130(Card021c1e44 *card, int idx, int flags);
extern int func_ov002_021de64c(int a, int b, int c, int unused3);
int func_ov002_022119bc(Card021c1e44 *card)
{
    int i;
    for (i = 0; i < 2; i++) {
        Entry *p = &data_ov002_022cd420[data_ov002_022cf16c.turnPlayer ^ i];
        if (p->flag != 0) {
            func_ov002_021df130(card, i, 0);
        } else {
            int side = p->side;
            int pos = p->pos;
            Ov002Slot *obj = &data_ov002_022cf16c.players[side & 1].slots[pos];
            if (p->packed == obj->card.index * 2 + obj->card.player)
                func_ov002_021de64c((int)card, side, pos, 0);
        }
    }
    return 0;
}
