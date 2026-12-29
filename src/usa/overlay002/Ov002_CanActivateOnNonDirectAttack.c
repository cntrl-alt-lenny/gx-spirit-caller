#include "../game/ov002_battle.h"

int Ov002_CanActivateOnNonDirectAttack(void) {
    return gOv002_Battle.direct == 0;
}
