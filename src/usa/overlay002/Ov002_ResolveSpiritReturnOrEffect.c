#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_resolve_moves.h"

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
