#include "../game/ov002_chain.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
extern int Ov002_DrawCards(int player, int count);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

int Ov002_ResolveCard7(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 2) {
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        Ov002_DrawCards(effect->player, 3);
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    }
    return 0;
}
