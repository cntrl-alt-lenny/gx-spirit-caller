#include "../game/system_calls.h"

void StoryEvent_SetTrigger(int trigger) {
    SAVED_SYSTEM()->event.trigger = trigger;
}
