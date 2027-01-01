#include "game/system_calls.h"

int SysWork_ReturnZeroStub(void) {
    (void)GetSystemWork();
    return 0;
}
