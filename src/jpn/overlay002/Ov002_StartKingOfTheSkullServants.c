#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

/* The cost: removes a card in the player's own grave, chosen from a list, from play. The list gets
 * the copy of this card as its argument. */
int Ov002_StartKingOfTheSkullServants(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
            return -1;
        }
        if (Ov002_CanActivateSpecialSummonFromList(effect, unusedPrevious) == 0) {
            return -1;
        }
        Ov002_ShowPrompt(effect->player, MSG_REMOVE_FROM_GRAVE);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id, effect->copy);
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_QueueRemoveFromPlayByGraveCopy(effect->player, Ov002_GetChosenListCard(), 0);
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
