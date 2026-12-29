/* Chapter 21. A menu in the script of its third part can put the duel off. */
#include "../game/ov000_core.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter21(StoryRequest *event) {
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
        if ((int)Save_GetSchoolLevel() < 13) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(21, 1, 0);
        system->staysUp = 1;
        Academy_OpenPlace(ACADEMY_OFFICIAL_FIELD);
        break;
    case 2:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 5;
            /* fallthrough */
        case 5:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(21, 2, 0);
            system->storyChosen = 1;
            break;
        case 4:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(21, 2, 1);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
            } else {
                event->chapterScript = CHAPTER_SCRIPT(21, 2, 2);
            }
            break;
        case 3:
            event->chapterScript = CHAPTER_SCRIPT(21, 2, 3);
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->partStep = 6;
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(21, 2, 4);
            SysWork_MarkStoryDay();
            SysWork_SetPlace(0);
            break;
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
            event->chapterScript = CHAPTER_SCRIPT(21, 3, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 21;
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
                event->chapterScript = CHAPTER_SCRIPT(21, 3, 4);
                system->staysUp = 0;
                SysWork_MarkStoryDay();
                Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
            } else {
                event->chapterScript = CHAPTER_SCRIPT(21, 3, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(21, 3, 3);
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->partStep = 5;
            }
            break;
        }
        break;
    }
}
