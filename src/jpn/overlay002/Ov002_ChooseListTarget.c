#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* Read the selection again for each part of the copy key, as in the original. */
int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;
    int filter = Ov002_GetCardListArgument(effect);

    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountListableCards(player, effect->id, filter) == 0) {
            return effect->category == OFF_FIELD_TRIGGER ? -1 : 1;
        }
        Ov002_ShowPrompt(player, MSG_LIST_TARGET);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effect->id, filter);
        EFFECTS.choiceState++;
        return 0;
    case 2: {
        Ov002CardWord *chosen = Ov002_GetChosenListCard();
        int area = Ov002_GetChosenListArea();
        Ov002CardWord *ownerWord = Ov002_GetChosenListCard();
        Ov002CardWord *indexWord = Ov002_GetChosenListCard();
        Ov002_AddListTarget(effect, chosen->player, area, indexWord->index * 2 + ownerWord->player);
        break;
    }
    }
    return 1;
}
