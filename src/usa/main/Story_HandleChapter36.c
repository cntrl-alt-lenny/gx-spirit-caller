/* Chapter 36. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter36(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    if (SysWork_IsWeekday() == 0) {
        return;
    }
    if (SysWork_GetTimeSlot() != 5) {
        return;
    }
    if (SysWork_GetDay() >= system->storyDay + 1) {
        event->chapterScript = CHAPTER_SCRIPT(36, 1, 0);
    }
}
