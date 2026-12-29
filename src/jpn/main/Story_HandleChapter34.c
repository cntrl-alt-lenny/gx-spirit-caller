/* Chapter 34. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter34(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fallthrough */
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetTimeSlot() != 0) {
                return;
            }
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
                return;
            }
            if (SysWork_GetDay() >= system->storyDay + 1) {
                event->chapterScript = CHAPTER_SCRIPT(34, 1, 0);
            }
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(34, 1, 1);
            return;
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(34, 2, 0);
        SysWork_AddMapMark(5);
        system->staysUp = 1;
        return;
    case 3:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 5) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(34, 3, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(34, 3, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(5);
                system->staysUp = 0;
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(34, 3, 2);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(34, 3, 3);
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->partStep = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            return;
        }
        break;
    case 4:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 2) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(34, 4, 0);
        SysWork_MarkStoryDay();
        return;
    }
}
