#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_attack.h"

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
    return Ov002_AiPickExpendableSlot(effect->player, fitting, 1) >= 0;
}
