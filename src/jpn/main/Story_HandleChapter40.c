/* Chapter 40. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter40(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(40, 1, 0);
        SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
        system->staysUp = 1;
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(40, 2, 0);
        Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        break;
    }
}
