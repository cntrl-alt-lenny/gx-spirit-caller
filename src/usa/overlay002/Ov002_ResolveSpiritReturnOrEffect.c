#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToHand(int, int, int);
extern int Ov002_ResolveDestroyFittingSlots(void *effect, int);
extern int Ov002_ResolveLifePointChanges(void *effect, int);
extern int Ov002_ResolveDrawCards(void *effect, int);
extern int func_ov002_0221a6a8(void *, int);
extern int func_ov002_0221b5e4(void *effect);
extern int Ov002_ResolveChangeFittingTargetPosition(void *effect);
extern int Ov002_ResolveSetTargetFaceDownDefence(void *effect, int);
extern int func_ov002_0222614c(void *effect);

int Ov002_ResolveSpiritReturnOrEffect(Ov002Effect *effect, int previous) {
    if (effect->category == 1 && effect->event == 5) {
        int side = effect->player;
        int slot = effect->slot;
        Ov002Slot *card = &SLOT(side, slot);
        if (effect->copy != COPY(card->card)) {
            return 0;
        }
        Ov002_ReturnSlotToHand((int)effect, side, slot);
        return 0;
    }
    switch (effect->id) {
    case 0x14fd:
        return func_ov002_0221a6a8(effect, previous);
    case YATA_GARASU:
        return func_ov002_0221b5e4(effect);
    case 0x1501:
        return Ov002_ResolveDrawCards(effect, previous);
    case 0x1502:
        return func_ov002_0221b5e4(effect);
    case 0x1503:
        return Ov002_ResolveChangeFittingTargetPosition(effect);
    case 0x1504:
        return func_ov002_0222614c(effect);
    case 0x1506:
        return Ov002_ResolveLifePointChanges(effect, previous);
    case 0x1526:
        return Ov002_ResolveDestroyFittingSlots(effect, previous);
    case TSUKUYOMI:
        return Ov002_ResolveSetTargetFaceDownDefence(effect, previous);
    }
    return 0;
}
