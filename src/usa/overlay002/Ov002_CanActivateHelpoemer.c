#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct F4 {
    unsigned short pad : 6;
    unsigned short field9 : 9;
    unsigned short rest : 1;
};

struct Self {
    unsigned short f0;
    struct F2 f2;
    struct F4 f4;
};

extern int Ov002_FindInGrave(unsigned int player, unsigned int copy);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

int Ov002_CanActivateHelpoemer(struct Self *self) {
    int idx = Ov002_FindInGrave(self->f2.bit0, self->f4.field9);
    unsigned int side;
    if (idx < 0)
        return 0;
    side = self->f2.bit0;
    if (!data_ov002_022cf08c.players[side & 1].grave[idx].battleDestructionMark)
        return 0;
    if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, self->f0, self->f4.field9) != 0)
        return 0;
    return data_ov002_022cf08c.players[(1 - self->f2.bit0) & 1].handCount != 0;
}
