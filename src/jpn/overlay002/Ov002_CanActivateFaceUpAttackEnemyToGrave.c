#include "../game/ov002_effect.h"

typedef unsigned int u32;

extern int Ov002_CanActivateEnemyOwnedMonsterToGrave(Ov002Effect *effect);

int Ov002_CanActivateFaceUpAttackEnemyToGrave(Ov002Effect *p) {
    if (Ov002_CanActivateEnemyOwnedMonsterToGrave(p)) {
        if (p->valueBit17 == 0) {
            return 0;
        }
        return p->valueBit14 == 0;
    }
    return 0;
}
