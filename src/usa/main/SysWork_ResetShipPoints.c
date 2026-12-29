#include "../game/system_calls.h"
#include "../game/system_work.h"

void SysWork_ResetShipPoints(void) {
    GetSystemWork()->shipPoints = 0;
}
