/* Chapter 12. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter12(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    if (SysWork_GetDuelist() != 3) {
        return;
    }
    event->chapterScript = CHAPTER_SCRIPT(12, 1, 0);
    SysWork_MarkStoryDay();
}
