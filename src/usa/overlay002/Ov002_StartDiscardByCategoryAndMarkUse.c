#include "../game/ov002_effect_steps.h"

enum { FRAME_SPELL = 7 };

extern int Card_GetFrame(int id);
extern int Card_IsMonster(int id);
extern void Ov002_RequestDiscardCostByCategory(int player, int count, int category);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* The cost is one card of the previous link's kind: a monster, a Spell or a Trap. A monster in the
 * back row or the field slot counts as a Spell. For frames other than 1, 7 and 8 the discard
 * request has no filter. */
int Ov002_StartDiscardByCategoryAndMarkUse(Ov002Effect *effect, Ov002Effect *previous) {
    int category = Card_GetFrame(previous->id);

    if (Card_IsMonster(previous->id) != 0) {
        u32 slot = previous->slot;

        if (slot >= FIRST_BACK_ROW && slot <= FIELD_SLOT) {
            category = FRAME_SPELL;
        }
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_RequestDiscardCostByCategory(effect->player, 1, category);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartMarkOncePerTurn(effect, previous);
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
