#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "game/ov002_extra_cards.h"

extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Card_IsInNeosGroup(int card);
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);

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
