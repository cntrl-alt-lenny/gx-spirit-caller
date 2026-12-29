/* Chapter 42. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter42(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 day;

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    day = SysWork_GetDay();
    if (day < system->storyDay + 3) {
        return;
    }
    if (SysWork_IsWeekday() == 0) {
        return;
    }
    if (SysWork_GetTimeSlot() == 5) {
        event->chapterScript = CHAPTER_SCRIPT(42, 1, 0);
    }
}
