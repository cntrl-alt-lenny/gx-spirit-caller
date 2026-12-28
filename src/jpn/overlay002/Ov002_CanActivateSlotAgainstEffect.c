#include "../game/ov002_chain.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other) {
    Ov002Effect card;
    int *z = (int *)&card;
    int id;
    z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
    id = Ov002_GetSlotCardId(side, zone);
    if (id == 0) return 0;
    card.player = (u16)side;
    card.slot = (u16)zone;
    card.id = id;
    card.swapPlayer = (u16)(player != side);
    card.copy = (u16)(gOv002_Duel.players[side & 1].slots[zone].card.player +
                       (gOv002_Duel.players[side & 1].slots[zone].card.index << 1));
    if (gOv002_Duel.players[side & 1].slots[zone].active != 0)
        return Ov002_CanUseFaceUpEffect(&card, other);
    return Ov002_CanPlayHandOrSetCard(&card, other);
}
