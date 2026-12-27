#include "../game/ov002_effect_steps.h"

extern int Ov002_FindFreeSpellZone(int self);

int Ov002_CanActivateEquipFromList(Ov002Effect *effect) {
    int freeSlot;
    int filter;
    unsigned short effectId;
    int count;

    freeSlot = Ov002_FindFreeSpellZone(effect->player);
    if (freeSlot < 0) {
        return 0;
    }
    filter = Ov002_GetCardListArgument(effect);
    effectId = effect->id;
    count = Ov002_CountListableCards(effect->player, effectId, filter);
    return (count != 0) ? 2 : 0;
}
