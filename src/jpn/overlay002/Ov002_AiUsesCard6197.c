#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int func_ov002_0228cf9c(int player, u32 mask, int limitTo1400);

/* Only for a card in Attack Position while a Battle Phase can still come, and when the
 * computer finds a target among the fitting slots. */
int Ov002_AiUsesCard6197(Ov002Effect *effect) {
    int fitting;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).battlePosition != 0) {
        return 0;
    }
    fitting = Ov002_GetFittingSlotsInCurrentMode(effect);
    return func_ov002_0228cf9c(effect->player, fitting, 1) >= 0;
}
