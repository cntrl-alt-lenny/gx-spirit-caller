#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

typedef unsigned int u32;

int Ov002_CanActivateFaceUpAttackEnemyToGrave(Ov002Effect *p) {
    if (Ov002_CanActivateEnemyOwnedMonsterToGrave(p)) {
        if (p->valueBit17 == 0) {
            return 0;
        }
        return p->valueBit14 == 0;
    }
    return 0;
}
