#include "../game/ov002_ai.h"

extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern int Card_GetDefence(int id);

int Ov002_AiUsesSilentFiend(Ov002Effect *effect) {
    Ov002CardWord *chosen;
    int id;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) < 0) {
        goto ret0;
    }
    chosen = Ov002_GetChosenListCard();
    id = chosen->id;
    if (Card_GetDefence(id) > 1800) {
        return 1;
    }
ret0:
    return 0;
}
