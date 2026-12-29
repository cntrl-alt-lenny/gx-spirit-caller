#include "../game/ov002_chain.h"

int Ov002_CanActivateDeFusion(void) {
    return gOv002_Chain.blockSpecialSummon == 0;
}
