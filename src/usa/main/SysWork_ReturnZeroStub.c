#include "../game/system_calls.h"

struct SavedSystem;

int SysWork_ReturnZeroStub(void) {
    (void)GetSystemWork();
    return 0;
}
