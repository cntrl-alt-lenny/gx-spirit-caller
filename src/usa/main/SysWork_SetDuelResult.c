#include "../game/story_events.h"
#include "../game/system_calls.h"

void SysWork_SetDuelResult(u32 result) {
    SAVED_SYSTEM()->duelResult = result;
}
