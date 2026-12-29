#include "../game/ov002_ai.h"
#include "../game/card_data.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

int Ov002_AiUsesTheShallowGrave(Ov002Effect *effect) {
    int threshold = 0;
    int id;
    int attack, defence;

    if (Ov002_AiChooseOneListCard(1 - effect->player, effect->id, 0) >= 0) {
        id = Ov002_GetChosenListCard()->id;
        if (Card_GetAttack(id) > Card_GetDefence(id)) {
            threshold = Card_GetAttack(id);
        } else {
            threshold = Card_GetDefence(id);
        }
    }
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        id = Ov002_GetChosenListCard()->id;
        Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 0);
        if (threshold <= ((attack > defence) ? attack : defence)) {
            threshold = (attack > defence) ? attack : defence;
        }
        if ((Card_GetAttack(id) > 1700 && Card_GetDefence(id) >= threshold) ||
                Card_GetFrame(id) == 1) {
            return 1;
        }
    }
    return 0;
}
