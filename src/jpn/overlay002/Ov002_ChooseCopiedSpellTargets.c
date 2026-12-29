/* Ov002_ChooseCopiedSpellTargets: sub-shape 3 sibling.
 *
 * Same shape + same recipe as Ov002_ResolveSerialSpell but different helper. */
#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"

int Ov002_ChooseCopiedSpellTargets(Ov002Effect *dst, Ov002Effect *src) {
    int r;
    dst->id = src->id;
    r = Ov002_RunEffectChoice(dst, src);
    dst->id = SERIAL_SPELL;
    return r;
}
