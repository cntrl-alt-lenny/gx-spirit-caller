#include "../game/scene.h"
#include "../game/system_calls.h"

StoryRequest * SysWork_GetStoryEvent(void) {
    return &SAVED_SYSTEM()->event;
}
