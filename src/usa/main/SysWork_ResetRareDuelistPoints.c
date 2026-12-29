#include "../game/system_calls.h"
#include "../game/system_work.h"

void SysWork_ResetRareDuelistPoints(void) {
    GetSystemWork()->rareDuelistPoints = 0;
}
