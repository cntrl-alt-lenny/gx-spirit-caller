/* Chapter 14. A menu in the script of its sixth part can put the duel off. */
#include "../game/ov000_core.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter14(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = CHAPTER_SCRIPT(14, 1, 0);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(14, 2, 0);
        SysWork_MarkStoryDay();
        break;
    case 3:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fallthrough */
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetDay() < system->storyDay + 1) {
                return;
            }
            if (SysWork_GetTimeSlot() == 5) {
                event->chapterScript = CHAPTER_SCRIPT(14, 3, 0);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(14, 3, 1);
            break;
        }
        break;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(14, 4, 0);
        SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
        system->staysUp = 1;
        break;
    case 5:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            event->chapterScript = CHAPTER_SCRIPT(14, 5, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(14, 5, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
            } else {
                event->chapterScript = CHAPTER_SCRIPT(14, 5, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(14, 5, 3);
            if (system->keepStoryDay == 0) {
                system->chapter = 14;
                system->part = 3;
                system->partStep = 4;
                system->dispatchAgain = 1;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    case 6:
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
            event->chapterScript = CHAPTER_SCRIPT(14, 6, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 14;
                system->part = 6;
                system->partStep = 4;
                system->dispatchAgain = 1;
                SysWork_SetPlace(0);
                system->dispatchAgain = 1;  /* a second time, as the original does */
            } else {
                if (system->storyChosen != 0) {
                    return;
                }
                if (SysWork_GetDuelResult() == RESULT_WON) {
                    event->chapterScript = CHAPTER_SCRIPT(14, 6, 1);
                } else {
                    event->chapterScript = CHAPTER_SCRIPT(14, 6, 2);
                }
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(14, 6, 3);
            SysWork_MarkStoryDay();
            Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
            system->staysUp = 0;
            break;
        }
        break;
    }
}
