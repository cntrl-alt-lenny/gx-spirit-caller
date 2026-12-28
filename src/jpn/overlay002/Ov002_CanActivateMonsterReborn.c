/* Skip Ov002_CanActivateSpecialSummonFromList while card 0x12fb is active. */
#include "../game/ov002_effect.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateMonsterReborn(Ov002Effect *arg0, Ov002Effect *arg1) {
    if (Ov002_CountActiveCards(0x12FB) > 0)
        return 0;
    return Ov002_CanActivateSpecialSummonFromList(arg0, arg1);
}
