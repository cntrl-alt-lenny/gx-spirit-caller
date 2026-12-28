#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveMarkPlayerAndCheckSanctuary(Ov002Effect *self, Ov002Effect *arg1) {
    Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
    if (!self->effectNegated) {
        if (gOv002_Duel.players[self->player & 1].slots[FIELD_SLOT].active == 0) return 0;
        if (gOv002_Duel.players[self->player & 1].slots[FIELD_SLOT].card.id != 0x175e)
                return 0;
        return Ov002_ResolveLifePointChanges(self, arg1);
    }
    return 0;
}
