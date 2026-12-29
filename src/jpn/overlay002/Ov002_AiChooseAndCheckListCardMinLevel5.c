#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetLevel(int id);

int Ov002_AiChooseAndCheckListCardMinLevel5(Ov002Effect *effect) {
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        return (int)Card_GetLevel(Ov002_GetChosenListCard()->id) >= 5;
    }
    return 0;
}
