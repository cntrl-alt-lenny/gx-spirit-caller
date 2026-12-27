#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int);
extern int Ov002_CanTribute(unsigned int self, unsigned int player, unsigned int slot);

int Ov002_CanActivateTributeForFusion(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(effect->player, effect->id, 0) != 0) {
        return 2;
    }
    return 0;
}
