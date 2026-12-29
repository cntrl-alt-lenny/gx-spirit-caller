#include "../game/system_calls.h"
#include "../game/system_work.h"

void SysWork_Clear8E4HighByte(void) {
    GetSystemWork()->rareDuelistPoints = 0;
}
