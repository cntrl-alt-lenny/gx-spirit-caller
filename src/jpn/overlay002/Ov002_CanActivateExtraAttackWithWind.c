#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CanActivateExtraAttack(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateExtraAttackWithWind(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CountFaceUpMonstersOfAttribute(0, 6) != 0 || Ov002_CountFaceUpMonstersOfAttribute(1,
            6) != 0) {
        return Ov002_CanActivateExtraAttack(effect, context);
    }
    return 0;
}
