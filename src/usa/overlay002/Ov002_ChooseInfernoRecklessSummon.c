/* Ov002_ChooseInfernoRecklessSummon: family 8 sibling (same helper as 022431a8). */
#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseInfernoRecklessSummon(Ov002Effect *effect) {
    Ov002_StoreFieldTargetCopy(effect, effect->eventPlayer, effect->eventSlot);
    return 1;
}
