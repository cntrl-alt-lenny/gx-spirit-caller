#include "game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateHeroSpirit: C-39 — guard on a global word == 3, then
 * return helper(bit0, 0xb, f0) != 0. */
typedef unsigned short u16;
extern char data_ov002_022d016c[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanActivateHeroSpirit(Ov002Effect *self) {
    if (*(int *)(data_ov002_022d016c + 0xcf8) != 3) return 0;
    return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0;
}
