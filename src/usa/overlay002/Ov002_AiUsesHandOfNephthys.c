#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesHandOfNephthys(Ov002Effect *effect, Ov002Effect *previous) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);

    if (Ov002_AiPickExpendableSlot(effect->player, mask, 1) < 0) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
