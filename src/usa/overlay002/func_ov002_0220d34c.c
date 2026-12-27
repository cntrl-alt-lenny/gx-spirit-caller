#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSpellImmunityMask(int self, int idx);
extern char data_ov002_022d0170[];
extern int func_0202ecb0(int card);
extern int Ov002_CountActiveCardsExceptSides(int, int, int);

int func_ov002_0220d34c(Ov002Effect *effect) {
    int slot = effect->slot;
    int immunity = Ov002_GetSpellImmunityMask(effect->player, slot);
    int copy = effect->copy;
    unsigned short entry = *(unsigned short *)(data_ov002_022d0170 + copy * 4);
    int id = (unsigned)(entry << 19) >> 19;

    if (func_0202ecb0(id) != 0 && Ov002_CountActiveCardsExceptSides(NEO_SPACE, effect->player,
            immunity) != 0) {
        return (int)effect->value == 0;
    }
    return (int)effect->value;
}
