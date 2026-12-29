#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsEffectMonster(int id);

int Ov002_AiChooseDifferentEffectMonster(Ov002Effect *effect) {
    if (Ov002_CountMonsters(effect->player) < 2) {
        return 0;
    }
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) < 0) {
        goto fail;
    }
    {
        int id = Ov002_GetChosenListCard()->id;
        return Card_IsEffectMonster(id) != 0 && id != effect->id;
    }
fail:
    return 0;
}
