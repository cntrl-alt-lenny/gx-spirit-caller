/* C++ because only there the parameter is read again after a small structure is assigned. */
extern "C" {
#include "../game/ov002_animation.h"

int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        Ov002EffectPoint *out);

/* Remembers the two board locations of an effect and works out where each one lies. */
int Ov002_SetDuelEffectLocations(Ov002Animation *effects, Ov002BoardLocation from,
        Ov002BoardLocation to) {
    effects->from = from;
    Ov002_GetDuelEffectPosition(effects, from.player, from.area, from.index, &effects->start);
    effects->to = to;
    Ov002_GetDuelEffectPosition(effects, to.player, to.area, to.index, &effects->end);
    return 1;
}
}
