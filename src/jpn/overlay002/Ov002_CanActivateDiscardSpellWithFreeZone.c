#include "../game/ov002_effect.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg);

int Ov002_CanActivateDiscardSpellWithFreeZone(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateDiscardSpellOnce(effect, previous);
}
