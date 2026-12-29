#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"

/* Ov002_HasHandCostByCategory accepts only Spell Cards for this kind. */
enum { HAND_COST_SPELL = 7 };

extern int Card_IsNegationException12D3Or147E(int card);

/* Answers an effect that targets this card. The frame of the answered card decides which hand cards
 * can pay the cost; a monster in the back row or the field slot counts as a Spell. */
int Ov002_CanActivateReplyToTargetWithHandCost(Ov002Effect *effect, Ov002Effect *previous) {
    int kind;
    int i;

    if (previous == 0) {
        return 0;
    }
    if (Card_IsNegationException12D3Or147E(previous->id) != 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Card_IsMonster(previous->id) == 0 ||
            (previous->slot >= FIRST_BACK_ROW && previous->slot <= FIELD_SLOT)) {
        if (previous->category != 0) {
            return 0;
        }
    }
    kind = Card_GetFrame(previous->id);
    if (Card_IsMonster(previous->id) != 0) {
        if (previous->slot >= FIRST_BACK_ROW && previous->slot <= FIELD_SLOT) {
            kind = HAND_COST_SPELL;
        }
    }
    if (Ov002_HasHandCostByCategory(effect->player, 1, effect->copy, kind) == 0) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        u16 target = Ov002_GetTargetSlot(previous, i);
        u16 ownLocation = (u16)((u8)effect->player | ((u8)effect->slot << 8));

        if (target == ownLocation) {
            return 1;
        }
    }
    return 0;
}
