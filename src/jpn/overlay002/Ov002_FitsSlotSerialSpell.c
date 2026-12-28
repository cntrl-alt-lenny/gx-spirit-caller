#include "../game/ov002_effect_steps.h"

/* Tests the slot as the effect one place before this one, whose card ID it borrows for the call. */
int Ov002_FitsSlotSerialSpell(Ov002Effect *effect, int player, int slot) {
    int fits;

    effect->id = effect[-1].id;
    fits = Ov002_EffectFitsSlot(effect, player, slot);
    effect->id = SERIAL_SPELL;
    return fits;
}
