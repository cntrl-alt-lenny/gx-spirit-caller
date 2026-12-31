#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

extern int Card_GetDefence(int id);

int Ov002_AiUsesSilentFiend(Ov002Effect *effect) {
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0 &&
            Card_GetDefence(Ov002_GetChosenListCard()->id) > 1800) {
        return 1;
    }
    return 0;
}
