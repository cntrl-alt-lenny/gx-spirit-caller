#include "../game/system_calls.h"

#define FX_MUL(a, b) (fx32)(((long long)(a) * (b) + 0x800LL) >> 12)

extern fx32 FX_Sqrt(fx32 value);

fx32 SysWork_GetPointDistance(void) {
    SavedSystem *system = SAVED_SYSTEM();
    fx32 dy = system->pointY - system->playerY;
    fx32 dx = system->pointX - system->playerX;

    return FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dy, dy));
}
