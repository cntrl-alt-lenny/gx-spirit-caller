#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestCardListChoice(int player, int effectId, int value);

/* In the end phase the opponent picks a card from the list. It is recorded as a target in the
 * grave of the effect's player. Other events need no choice. */
int Ov002_ChooseOpponentPicksOwnGraveOnEventFive(Ov002Effect *effect) {
    if (effect->event == EVENT_END_PHASE) {
        switch (EFFECTS.choiceState) {
        case 0:
            Ov002_RequestCardListChoice(1 - effect->player, effect->id, 0);
            EFFECTS.choiceState++;
            return 0;
        case 1:
            Ov002_AddListTarget(effect, effect->player, GRAVE, DUEL.replyValues[1]);
            return 1;
        }
    }
    return 1;
}
