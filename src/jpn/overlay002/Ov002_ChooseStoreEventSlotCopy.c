/* Ov002_ChooseStoreEventSlotCopy: family 8 sibling (different helper). */
#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseStoreEventSlotCopy(Ov002Effect *effect) {
    Ov002_StoreFieldTargetCopy(effect, effect->eventPlayer, effect->eventSlot);
    return 1;
}
