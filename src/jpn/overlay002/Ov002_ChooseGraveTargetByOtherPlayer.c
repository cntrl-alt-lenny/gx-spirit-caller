#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestCardListChoice(int player, int effectId, int value);

/* The other player picks a card listed from the Graveyard of the effect's player. Returns 0 while the
 * choice runs, 1 when done, -1 if there is no card to list. */
int Ov002_ChooseGraveTargetByOtherPlayer(Ov002Effect *effect) {
    unsigned player = effect->player;

    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountListableCards(player, effect->id, player) == 0) {
            return -1;
        }
        EFFECTS.choiceState++;
        return 0;
    case 1:
        Ov002_RequestCardListChoice(1 - player, effect->id, player);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_AddListTarget(effect, player, GRAVE, DUEL.replyValues[1]);
    }
    return 1;
}
