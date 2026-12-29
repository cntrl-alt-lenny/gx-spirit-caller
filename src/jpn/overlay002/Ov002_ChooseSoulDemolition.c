#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_request.h"

/* The player picks a listed card, then the opponent does. Each pick is skipped if cards cannot be
 * removed from that Graveyard or none is listed. targets[2] holds the answer to the offer: with 0
 * nothing is chosen. */
int Ov002_ChooseSoulDemolition(Ov002Effect *effect) {
    if (effect->targets[2] == 0) {
        return 1;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player) != 0 &&
                Ov002_CountListableCards(effect->player, effect->id, 0) != 0) {
            Ov002_RequestCardListChoice(effect->player, effect->id, 0);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState += 2;
    case 2:
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) != 0 &&
                Ov002_CountListableCards(1 - effect->player, effect->id, 0) != 0) {
            Ov002_RequestCardListChoice(1 - effect->player, effect->id, 0);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState += 2;
    case 4:
        return 1;
    case 1:
    case 3:
        Ov002_AddListTarget(effect, DUEL.replyValues[1] & 1, GRAVE, DUEL.replyValues[1]);
        EFFECTS.choiceState++;
        return 0;
    }
    return 0;
}
