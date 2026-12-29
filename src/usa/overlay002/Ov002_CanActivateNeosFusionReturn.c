#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "game/ov002_extra_cards.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsInNeosGroup(int card);

int Ov002_CanActivateNeosFusionReturn(Ov002Effect *effect) {
    int slot = effect->slot;
    int immunity = Ov002_GetSpellImmunityMask(effect->player, slot);
    int copy = effect->copy;
    int id = DUEL.records[copy].id;

    if (Card_IsInNeosGroup(id) != 0 && Ov002_CountActiveCardsExceptSides(NEO_SPACE, effect->player,
            immunity) != 0) {
        return (int)effect->value == 0;
    }
    return (int)effect->value;
}
