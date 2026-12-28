#include "../game/ov002_effect.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateThePuppetMagicOfDarkRuler(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous) != 0 ? 2 : 0;
}
