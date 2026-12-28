#include "../game/ov002_effect_steps.h"

/* The two lists of Ov002_ListCardsForBookOfLife: the own Graveyard, then the other one. */
enum { LIST_REVIVABLE = 0, LIST_REMOVABLE = 1 };

/* Chooses the monster to revive, then the opposing one to remove from play. The selection is read
 * again for each part of the copy key, as in the original. */
int Ov002_ChooseBookOfLife(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountListableCards(effect->player, effect->id, LIST_REVIVABLE) == 0) {
            return -1;
        }
        if (Ov002_CountListableCards(effect->player, effect->id, LIST_REMOVABLE) == 0) {
            return -1;
        }
        Ov002_ShowPrompt(effect->player, MSG_LIST_TARGET);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, LIST_REVIVABLE);
        EFFECTS.choiceState++;
        return 0;
    case 2: {
        Ov002CardWord *chosen = Ov002_GetChosenListCard();
        Ov002CardWord *ownerWord = Ov002_GetChosenListCard();
        Ov002CardWord *indexWord = Ov002_GetChosenListCard();

        Ov002_AddListTarget(effect, chosen->player, GRAVE,
                indexWord->index * 2 + ownerWord->player);
        EFFECTS.choiceState++;
        return 0;
    }
    case 3:
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        EFFECTS.choiceState++;
        return 0;
    case 4:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, LIST_REMOVABLE);
        EFFECTS.choiceState++;
        return 0;
    case 5: {
        Ov002CardWord *chosen = Ov002_GetChosenListCard();
        Ov002CardWord *ownerWord = Ov002_GetChosenListCard();
        Ov002CardWord *indexWord = Ov002_GetChosenListCard();

        Ov002_AddListTarget(effect, chosen->player, GRAVE,
                indexWord->index * 2 + ownerWord->player);
        EFFECTS.choiceState++;
        return 0;
    }
    default:
        return 1;
    }
}
