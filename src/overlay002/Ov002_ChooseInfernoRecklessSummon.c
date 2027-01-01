#include "game/ov002_effect.h"
#include "game/ov002_choose_targets.h"

/* No choice: the target is the card in the slot that the event names. */
int Ov002_ChooseInfernoRecklessSummon(Ov002Effect *effect) {
    Ov002_StoreFieldTargetCopy(effect, effect->eventPlayer, effect->eventSlot);
    return 1;
}
