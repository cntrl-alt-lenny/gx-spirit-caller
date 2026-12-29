#include "../game/story_chapters.h"
#include "../game/system_calls.h"

int Story_GetPart(void) {
    return SAVED_SYSTEM()->part;
}
