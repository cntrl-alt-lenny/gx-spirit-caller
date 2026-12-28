#include "../game/ov002_effect.h"

typedef unsigned short u16;

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveChangeSidesOrLifePoints(Ov002Effect *self, Ov002Effect *arg1)
{
    if (self->event == 2)
        return Ov002_ResolveLifePointChanges(self, arg1);
    Ov002_QueueRemoveSlotEffect(self->player, self->slot, self->id, 1);
    Ov002_QueueAddSlotEffect(self->player, self->slot, self->id, 5, 1 - self->player);
    Ov002_RequestChangeControl(self->player, self->slot);
    return 0;
}
