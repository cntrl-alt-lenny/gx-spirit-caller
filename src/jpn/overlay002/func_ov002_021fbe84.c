#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad:6, index:9, last:1;
    u16 extra[7];
    u32 value;
} Card;

extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_021fc2f8(Card *self, Card *other);
int func_ov002_021fbe84(int player, int side, int zone, Card *other) {
    Card card;
    int *z = (int *)&card;
    int id;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    id = func_ov002_021b9dec(side, zone);
    if (id == 0) return 0;
    card.side = (u16)side;
    card.zone = (u16)zone;
    card.id = id;
    card.flip = (u16)(player != side);
    card.index = (u16)(data_ov002_022cf08c.players[side & 1].slots[zone].card.player +
                       (data_ov002_022cf08c.players[side & 1].slots[zone].card.index << 1));
    if (data_ov002_022cf08c.players[side & 1].slots[zone].active != 0)
        return func_ov002_021fc0b0(&card, other);
    return func_ov002_021fc2f8(&card, other);
}
