#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 low:6, index:9, high:1; u16 pad; u32 a, b, c, value; } Card;

extern int Ov002_CanPlayHandOrSetCard(Card *self, Card *other);
int Ov002_CanPlayHandCardById(int side, int slot, u16 id) {
    Card card = {0};
    Ov002CardWord *flags;
    u16 index;
    Ov002Player *player = &data_ov002_022cf08c.players[side & 1];
    card.id = id;
    card.side = (u16)side;
    card.zone = HAND;
    flags = &player->hand[slot];
    index = flags->index * 2 + flags->player;
    card.index = index;
    card.tag = 0;
    return Ov002_CanPlayHandOrSetCard(&card, 0);
}
