#include "../game/ov002_effect_steps.h"

extern char *Card_GetAttributeName(int attribute);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern int Ov002_SlotHasAttribute(int player, int slot, int attribute);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes);

/* The player and then the opponent answer an attribute request. Destruction is requested for all
 * face-up monsters of the final attribute. */
int Ov002_ResolveEarthshaker(Ov002Effect *effect) {
    int i, slot, side, attribute, mask;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestAttribute(effect->player, effect->id, 2, 0xff);
        return 0x7f;
    case 0x7f:
        Ov002_RequestAttribute(1 - effect->player, effect->id, 1, DUEL.replyValues[0]);
        return 0x7e;
    case 0x7e:
        Ov002_ShowOpponentSelection(effect->player,
                (int)Card_GetAttributeName(DUEL.replyValues[1]));
        return 0x7d;
    case 0x7d:
        attribute = DUEL.replyValues[1];
        mask = 0;
        for (i = 0; i < 2; i++) {
            if (i) {
                side = effect->player;
            } else {
                side = 1 - effect->player;
            }
            for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                if (SLOT(side, slot).card.id && SLOT(side, slot).faceUp) {
                    if (Ov002_SlotHasAttribute(side, slot, attribute)) {
                        mask |= 1 << (side * 16 + slot);
                    }
                }
            }
        }
        Ov002_DestroySlots(effect, mask);
        return 0;
    }
    return 0;
}
