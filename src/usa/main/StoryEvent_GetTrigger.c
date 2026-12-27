#include "../game/system_calls.h"

u32 StoryEvent_GetTrigger(StoryRequest *event) {
    (void)GetSystemWork();
    return event->trigger;
}
