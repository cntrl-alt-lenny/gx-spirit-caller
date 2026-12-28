#include "../game/ov002_effect_steps.h"

extern void Ov002_SetChosenListIndex(int index);
extern int Ov002_ReturnSlotToDeck(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReturnSelfAndSummonFirstChoice(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        Ov002Slot *row = DUEL.players[effect->player & 1].slots;
        if (effect->copy != COPY(row[effect->slot].card)) {
            return 0;
        }
        if (Ov002_CanActivateEffect(effect, previous) == 0) {
            return 0;
        }
        Ov002_ReturnSlotToDeck(effect, effect->player, effect->slot);
        return 0x7f;
    }
    case 0x7f: {
        Ov002CardWord *p;
        Ov002_ListCards(effect->player, effect->id, 0);
        Ov002_SetChosenListIndex(0);
        p = Ov002_GetChosenListCard();
        Ov002_StartSpecialSummonAskPosition(effect->player, p, 1, 0);
        return 0;
    }
    }
    return 0;
}
