#include "../game/ov002_summon.h"

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);

int Ov002_CanActivateHornOfHeaven(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002Slot *summoned;

    if (previous != 0) {
        return 0;
    }
    switch (effect->event) {
    case RESPOND_NORMAL_SUMMON:
    case RESPOND_FLIP_SUMMON:
    case RESPOND_SPECIAL_SUMMON:
        summoned = &SLOT(effect->eventPlayer, effect->eventSlot);
        if (summoned->card.id == 0) {
            return 0;
        }
        return Ov002_CountTributableMonstersExcept(effect->player,
                (u16)((u8)effect->eventPlayer | ((u8)effect->eventSlot << 8))) != 0;
    default:
        return 0;
    }
}
