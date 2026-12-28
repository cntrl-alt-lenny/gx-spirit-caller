#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
extern int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveApplyOwnPlayerEffectByTurn(Ov002Effect *p, Ov002Effect *unused1);
extern int Ov002_ResolveApplyOpposingPlayerEffectByTurn(Ov002Effect *effect);
extern int Ov002_ResolveChangeFittingTargetPosition(Ov002Effect *effect);
extern int Ov002_ResolveSetTargetFaceDownDefence(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveApplyEffectToOpponent(Ov002Effect *effect);

int Ov002_ResolveSpiritReturnOrEffect(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 1 && effect->event == 5) {
        int side = effect->player;
        int slot = effect->slot;
        Ov002Slot *card = &SLOT(side, slot);
        if (effect->copy != COPY(card->card)) {
            return 0;
        }
        Ov002_ReturnSlotToHand(effect, side, slot);
        return 0;
    }
    switch (effect->id) {
    case 0x14fd:
        return Ov002_ResolveApplyOwnPlayerEffectByTurn(effect, previous);
    case YATA_GARASU:
        return Ov002_ResolveApplyOpposingPlayerEffectByTurn(effect);
    case 0x1501:
        return Ov002_ResolveDrawCards(effect, previous);
    case 0x1502:
        return Ov002_ResolveApplyOpposingPlayerEffectByTurn(effect);
    case 0x1503:
        return Ov002_ResolveChangeFittingTargetPosition(effect);
    case 0x1504:
        return Ov002_ResolveApplyEffectToOpponent(effect);
    case 0x1506:
        return Ov002_ResolveLifePointChanges(effect, previous);
    case 0x1526:
        return Ov002_ResolveDestroyFittingSlots(effect, previous);
    case TSUKUYOMI:
        return Ov002_ResolveSetTargetFaceDownDefence(effect, previous);
    }
    return 0;
}
