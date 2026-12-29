/* Chapter 8. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter8(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(8, 1, 0);
        SysWork_MarkStoryDay();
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
        event->chapterScript = CHAPTER_SCRIPT(8, 2, 0);
        SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
        system->staysUp = 1;
        return;
    case 3:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(8, 3, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(8, 3, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                system->staysUp = 0;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(8, 3, 2);
            }
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(8, 3, 3);
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->partStep = 5;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    }
}
