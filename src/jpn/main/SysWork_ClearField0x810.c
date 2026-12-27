#include "../game/system_calls.h"

#include <nitro/mi.h>

void SysWork_ClearField0x810(void) {
    Fill32(0, &SAVED_SYSTEM()->event, sizeof(StoryRequest));
}
