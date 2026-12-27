#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 pad:6, index:9, last:1; u16 extra[7]; u32 value; } Card;

extern int Ov002_CanPlayHandOrSetCard(Card *self, Card *other);
int Ov002_CanActivateHandAgainstEffect(int player, int index, Card *other) {
 Card card;
 int *z = (int *)&card;
 Ov002CardWord *p = &data_ov002_022cf08c.players[player & 1].hand[index];
 z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
 card.side=(u16)player;
 card.zone=HAND;
 card.id=p->id;
 card.flip=0;
 card.index=(u16)(p->player+(p->index<<1));
 return Ov002_CanPlayHandOrSetCard(&card,other);
}
