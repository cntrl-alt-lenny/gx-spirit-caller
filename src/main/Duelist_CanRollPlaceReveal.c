#include "game/duelist.h"

int Duelist_CanRollPlaceReveal(int duelist) {
    GetSystemWork();
    if (Duelist_GetDuelCount(duelist) >= 5 && Duelist_GetPlaceRevealChance(duelist) > 0) {
        return 1;
    }
    return 0;
}
