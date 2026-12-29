#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiCanEquipOrListCards(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        if (Ov002_AiPickEquipTarget(effect, effect->player, -1, 0) >= 0) {
            if (Ov002_AiAcceptsFieldDuplicate(effect, previous)) {
                return 1;
            }
        }
        return 0;
    } else {
        int value = Ov002_GetCardListArgument(effect);
        return Ov002_CountListableCards(effect->player ^ effect->swapPlayer, effect->id, value) > 0;
    }
}
