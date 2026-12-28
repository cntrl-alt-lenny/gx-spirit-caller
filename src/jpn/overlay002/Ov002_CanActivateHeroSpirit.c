#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
extern char data_ov002_022d008c[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanActivateHeroSpirit(Ov002Effect *self) {
    if (*(int *)(data_ov002_022d008c + 0xcf8) != 3) return 0;
    return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0;
}
