#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

/* The copy that was removed for a time must still be removed from play. If the card removed itself,
 * that copy must also still have the effect's card id. */
int Ov002_CanActivateReturnRemovedCopy(Ov002Effect *effect) {
    u32 copy;
    u16 location;

    if (effect->category != OFF_FIELD_TRIGGER) {
        return 0;
    }
    copy = effect->value >> 3;
    location = Ov002_FindCard(copy);
    if (((location >> 8) & 0xff) == REMOVED) {
        if (copy == effect->copy) {
            u16 id = effect->id;

            if (id != DUEL.records[copy].id) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
