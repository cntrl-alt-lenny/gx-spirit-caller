#include "../game/ov002_effect_steps.h"

/* Return a card from the player's grave to the hand, or to the Fusion Deck for a Fusion Monster. */
extern int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

/* Before the End Phase, only mark the player for this turn. In the End Phase, let the player choose
 * a listed card and take it back. */
int Ov002_ResolveReturnOfTheDoomed(Ov002Effect *effect) {
    if (TURN.phase != END_PHASE) {
        if (effect->effectNegated) {
            return 0;
        }
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_MONSTER_TO_HAND);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, Ov002_GetChosenListCard());
        return 0x78;
    default:
        return 0;
    }
}
