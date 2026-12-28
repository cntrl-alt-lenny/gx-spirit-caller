#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
int Ov002_CanPlayHandCardById(int side, int slot, int id) {
    Ov002Effect card = {0};
    Ov002CardWord *flags;
    u16 index;
    Ov002Player *player = &gOv002_Duel.players[side & 1];
    card.id = id;
    card.player = (u16)side;
    card.slot = HAND;
    flags = &player->hand[slot];
    index = flags->index * 2 + flags->player;
    card.copy = index;
    card.event = 0;
    return Ov002_CanPlayHandOrSetCard(&card, 0);
}
