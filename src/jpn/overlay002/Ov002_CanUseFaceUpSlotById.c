#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanUseFaceUpSlotById(int side, int slot, u16 id) {
    Ov002Effect card = {0};
    Ov002CardWord *flags;
    u16 index;
    Ov002Player *player = &gOv002_Duel.players[side & 1];
    card.id = id;
    card.player = (u16)side;
    card.slot = (u16)slot;
    flags = &player->slots[slot].card;
    index = flags->index * 2 + flags->player;
    card.copy = index;
    card.event = 0;
    return Ov002_CanUseFaceUpEffect(&card, 0);
}
