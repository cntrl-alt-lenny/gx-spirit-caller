#include "../game/system_calls.h"

#include <nitro/mi.h>

void SysWork_ClearStoryEvent(void) {
    Fill32(0, &SAVED_SYSTEM()->event, sizeof(StoryRequest));
}
