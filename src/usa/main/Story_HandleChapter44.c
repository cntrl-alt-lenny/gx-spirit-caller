/* Chapter 44. */
#include "../game/ov000_core.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter44(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 5;
            /* fallthrough */
        case 5:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetDay() < system->storyDay + 1) {
                return;
            }
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(44, 1, 0);
            SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
            system->staysUp = 1;
            break;
        case 4:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(44, 1, 1);
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(44, 1, 5);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
            } else {
                event->chapterScript = CHAPTER_SCRIPT(44, 1, 3);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(44, 1, 4);
            if (system->keepStoryDay == 0) {
                system->part = 1;
                system->partStep = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(44, 2, 0);
        if (system->keepStoryDay == 0) {
            SysWork_SetPlace(0);
        }
        break;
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
            event->chapterScript = CHAPTER_SCRIPT(44, 3, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 44;
                system->part = 3;
                system->partStep = 1;
                system->dispatchAgain = 1;
                SysWork_SetPlace(0);
                return;
            }
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(44, 3, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                system->staysUp = 0;
                Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
                MapPlace_Open(MAP_OLD_CASTLE);
                MapPlace_Open(MAP_HAUNTED_DORM);
                MapPlace_Open(MAP_COLISEUM);
                MapPlace_Open(MAP_SPIRIT_GATES);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(44, 3, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(44, 3, 3);
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->partStep = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    }
}
