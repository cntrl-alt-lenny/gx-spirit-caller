/* Ov002_ChooseCopiedSpellTargets: sub-shape 3 sibling.
 *
 * Same shape + same recipe as Ov002_ResolveSerialSpell but different helper. */
#include "game/ov002_effect.h"

extern int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ChooseCopiedSpellTargets(Ov002Effect *dst, Ov002Effect *src) {
    int r;
    dst->id = src->id;
    r = Ov002_RunEffectChoice(dst, src);
    dst->id = 0x183e;
    return r;
}
