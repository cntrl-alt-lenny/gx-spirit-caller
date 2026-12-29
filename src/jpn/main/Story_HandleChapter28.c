/* Chapter 28. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter28(StoryRequest *event) {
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
        event->chapterScript = CHAPTER_SCRIPT(28, 1, 0);
        Academy_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
        system->staysUp = 1;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(28, 2, 0);
        Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP) {
            event->chapterScript = CHAPTER_SCRIPT(28, 3, 0);
        }
        return;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(28, 4, 0);
        return;
    case 5:
        event->chapterScript = CHAPTER_SCRIPT(28, 5, 0);
        return;
    case 6:
        event->chapterScript = CHAPTER_SCRIPT(28, 6, 0);
        system->staysUp = 0;
        return;
    case 7:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_SLEEP) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(28, 7, 0);
        SysWork_AddMapMark(7);
        system->staysUp = 1;
        return;
    case 8:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 7) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(28, 8, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(28, 8, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(28, 8, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(28, 8, 3);
            SysWork_MarkStoryDay();
            system->staysUp = 0;
            SysWork_RemoveMapMark(7);
            return;
        }
        return;
    }
}
