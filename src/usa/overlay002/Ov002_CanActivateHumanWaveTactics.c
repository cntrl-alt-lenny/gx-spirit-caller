#include "game/ov002_areas.h"

/* Require both the player effect and a non-zero count before checking for a free summon zone. */

struct Func022087f8F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func022087f8Self {
    unsigned short f0;
    struct Func022087f8F2 f2;
};

extern int Ov002_SlotHasEffect(unsigned int player, int slot, unsigned int effectId);
extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Func022087f8Self *effect, int arg1);

int Ov002_CanActivateHumanWaveTactics(struct Func022087f8Self *self, int arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, self->f0) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf09c + (self->f2.bit0 & 1) * 0x868) == 0)
        return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
