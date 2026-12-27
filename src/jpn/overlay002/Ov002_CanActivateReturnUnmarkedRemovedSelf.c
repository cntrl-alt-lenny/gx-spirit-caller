#include "game/ov002_areas.h"
#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_FindCard(int copy);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

int Ov002_CanActivateReturnUnmarkedRemovedSelf(struct Ov002Self *self) {
    int (*fn)(int) = (int (*)(int))Ov002_CanSpecialSummon;
    if (fn(self->b0) == 0)
        return 0;

    u16 sf4 = *(u16 *)((char *)self + 4);
    unsigned int field9 = ((unsigned int)(sf4 << 17)) >> 23;
    int r = Ov002_FindCard(field9);
    u16 lo16 = (u16)r;
    if (((lo16 >> 8) & 0xff) != 0xf)
        return 0;

    u16 sf4b = *(u16 *)((char *)self + 4);
    unsigned int field9b = ((unsigned int)(sf4b << 17)) >> 23;
    if (Ov002_SlotHasEffectValue(self->b0, PLAYER_EFFECTS, 0x16be, field9b) == 0)
        return 1;
    return 0;
}
