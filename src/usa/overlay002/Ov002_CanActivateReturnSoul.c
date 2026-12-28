/* Ov002_CanActivateReturnSoul: global-check + helper-tail. */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateReturnSoul(Ov002Effect *self, Ov002Effect *arg) {
    if (gOv002_Duel.phase != 5) return 0;
    return Ov002_CanActivateWithListableCard(self, arg);
}
