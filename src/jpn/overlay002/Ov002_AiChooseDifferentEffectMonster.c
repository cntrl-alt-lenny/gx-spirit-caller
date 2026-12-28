#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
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
