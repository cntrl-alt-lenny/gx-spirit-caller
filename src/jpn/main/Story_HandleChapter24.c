/* Chapter 24. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter24(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 2) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(24, 1, 0);
        SysWork_MarkStoryDay();
        system->secondShipEnabled = 1;
        return;
    case 2:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_MAP) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(24, 2, 0);
        SysWork_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
        system->staysUp = 1;
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(24, 3, 0);
        Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
        return;
    }
}
