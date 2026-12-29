#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"

/* Resolve under the copied card ID, then restore the ID of Serial Spell. */

int Ov002_ResolveSerialSpell(Ov002Effect *dst, Ov002Effect *src) {
    int r;
    dst->id = src->id;
    r = Ov002_ResolveEffect(dst, src);
    dst->id = SERIAL_SPELL;
    return r;
}
