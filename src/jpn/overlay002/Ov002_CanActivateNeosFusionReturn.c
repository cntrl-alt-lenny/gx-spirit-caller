#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern char gOv002_DuelCardRecords[];
extern int Card_IsInNeosGroup(int card);
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);

int Ov002_CanActivateNeosFusionReturn(Ov002Effect *effect) {
    int slot = effect->slot;
    int immunity = Ov002_GetSpellImmunityMask(effect->player, slot);
    int copy = effect->copy;
    unsigned short entry = *(unsigned short *)(gOv002_DuelCardRecords + copy * 4);
    int id = (unsigned)(entry << 19) >> 19;

    if (Card_IsInNeosGroup(id) != 0 && Ov002_CountActiveCardsExceptSides(NEO_SPACE, effect->player,
            immunity) != 0) {
        return (int)effect->value == 0;
    }
    return (int)effect->value;
}
