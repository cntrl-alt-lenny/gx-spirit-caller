#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

extern unsigned int Card_GetType(int id);

/* Spells, and monster cards acting from the back row, are checked as Spells. */
int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot) {
    if (Card_GetType(effect->id) == CARD_TYPE_TRAP) {
        return Ov002_IsUnaffectedByTrap(player, slot, player != effect->player);
    }
    if (Card_GetType(effect->id) == CARD_TYPE_SPELL ||
            (effect->slot >= FIRST_BACK_ROW && effect->slot < FIELD_SLOT &&
                    Card_IsMonster(effect->id) != 0)) {
        return Ov002_IsUnaffectedBySpell(player, slot, player != effect->player);
    }
    return 0;
}
