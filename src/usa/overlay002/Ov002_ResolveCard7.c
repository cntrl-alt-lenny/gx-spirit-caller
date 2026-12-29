#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveCard7(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 2) {
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        Ov002_QueueEffectDraw(effect->player, 3);
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    }
    return 0;
}
