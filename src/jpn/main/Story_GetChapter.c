#include "../game/story_chapters.h"
#include "../game/system_calls.h"

int Story_GetChapter(void) {
    return SAVED_SYSTEM()->chapter;
}
