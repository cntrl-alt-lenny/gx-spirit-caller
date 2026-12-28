#include "game/ov002_areas.h"

/* Ov002_CanActivateHeroSpirit: C-39 — guard on a global word == 3, then
 * return helper(bit0, 0xb, f0) != 0. */
typedef unsigned short u16;
struct S0220c430 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022d016c[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
int Ov002_CanActivateHeroSpirit(struct S0220c430 *self) {
    if (*(int *)(data_ov002_022d016c + 0xcf8) != 3) return 0;
    return Ov002_SlotHasEffect(self->bit0, PLAYER_EFFECTS, self->f0) != 0;
}
