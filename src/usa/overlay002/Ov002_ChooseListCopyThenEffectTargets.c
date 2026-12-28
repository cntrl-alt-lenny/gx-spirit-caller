#include "../game/ov002_effect_steps.h"

extern int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous);

/* For card 0x1935: chooses a listed card and stores it as a target, then runs the Choose handler of
 * the first target's card, with the effect taking that card's id for the call. */
int Ov002_ChooseListCopyThenEffectTargets(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_CountListableCards(player, effect->id, 0) == 0) {
            return 1;
        }
        Ov002_ShowPrompt(player, MSG_LIST_TARGET);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, 0);
        EFFECTS.startState++;
        return 0;
    case 2: {
        Ov002CardWord *chosen = Ov002_GetChosenListCard();
        int area = Ov002_GetChosenListArea();
        Ov002CardWord *owner = Ov002_GetChosenListCard();
        Ov002CardWord *number = Ov002_GetChosenListCard();

        Ov002_AddListTarget(effect, chosen->player, area, number->index * 2 + owner->player);
        EFFECTS.startState++;
        return 0;
    }
    case 3: {
        int done;

        effect->id = DUEL.records[Ov002_GetTargetCopy(effect, 0)].id;
        done = Ov002_RunEffectChoice(effect, previous);
        effect->id = 0x1935;
        if (done == 0) {
            return 0;
        }
        EFFECTS.startState = 0;
        return 1;
    }
    default:
        return 1;
    }
}
