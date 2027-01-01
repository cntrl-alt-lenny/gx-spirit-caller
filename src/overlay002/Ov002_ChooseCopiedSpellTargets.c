#include "game/card_ids.h"
#include "game/ov002_effect.h"
#include "game/ov002_chain.h"

/* Chooses under the copied card's ID, then restores the ID of Serial Spell. */
int Ov002_ChooseCopiedSpellTargets(Ov002Effect *effect, Ov002Effect *copied) {
    int result;
    effect->id = copied->id;
    result = Ov002_RunEffectChoice(effect, copied);
    effect->id = SERIAL_SPELL;
    return result;
}
