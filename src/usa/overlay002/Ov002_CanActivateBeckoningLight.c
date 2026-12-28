#include "../game/ov002_effect.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern int Ov002_CountInGraveByAttribute(int player, int attribute);

int Ov002_CanActivateBeckoningLight(Ov002Effect *self) {
    int result1 = Ov002_CountHandExceptSource(self, self->player);
    int result2 = Ov002_CountInGraveByAttribute(self->player, 1);
    if (result2 == 0) return 0;
    if (result1 != 0) {
        return result1 <= result2;
    }
    return 0;
}
