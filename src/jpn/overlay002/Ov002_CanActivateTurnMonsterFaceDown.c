#include "../game/ov002_effect_steps.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_LacksPlayerEffect1A1B(int bit);

int Ov002_CanActivateTurnMonsterFaceDown(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    return Ov002_LacksPlayerEffect1A1B(effect->player) != 0;
}
