#include "../game/ov002_effect.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateOrdealOfATraveler(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountHandExceptSource(effect, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateOnOpposingAttack(effect, previous);
}
