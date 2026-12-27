#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad:6, index:9, last:1;
    u16 extra[7];
    u32 value;
} Card;

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanUseFaceUpEffect(Card *self, Card *other);
extern int Ov002_CanPlayHandOrSetCard(Card *self, Card *other);
int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Card *other) {
    Card card;
    int *z = (int *)&card;
    int id;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    id = Ov002_GetSlotCardId(side, zone);
    if (id == 0) return 0;
    card.side = (u16)side;
    card.zone = (u16)zone;
    card.id = id;
    card.flip = (u16)(player != side);
    card.index = (u16)(data_ov002_022cf08c.players[side & 1].slots[zone].card.player +
                       (data_ov002_022cf08c.players[side & 1].slots[zone].card.index << 1));
    if (data_ov002_022cf08c.players[side & 1].slots[zone].active != 0)
        return Ov002_CanUseFaceUpEffect(&card, other);
    return Ov002_CanPlayHandOrSetCard(&card, other);
}
