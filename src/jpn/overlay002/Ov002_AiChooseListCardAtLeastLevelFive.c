#include "../game/ov002_ai.h"

extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern unsigned int Card_GetLevel(int id);

int Ov002_AiChooseListCardAtLeastLevelFive(Ov002Effect *effect) {
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        return (int)Card_GetLevel(Ov002_GetChosenListCard()->id) >= 5;
    }
    return 0;
}
