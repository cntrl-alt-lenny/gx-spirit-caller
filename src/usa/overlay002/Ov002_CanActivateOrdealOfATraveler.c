#include "../game/ov002_effect.h"

/* Ov002_CanActivateOrdealOfATraveler: E5 chain helper1(self, bit0) eq early + tail. */

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateOrdealOfATraveler(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CountHandExceptSource(self, self->player) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg1);
}
