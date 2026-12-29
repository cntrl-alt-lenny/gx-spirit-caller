/* Chapter 35. A menu in the script of its third part can put the duel off. */
#include "../game/ov000_core.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter35(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetWeekday() == MONDAY || SysWork_GetWeekday() == TUESDAY
                || SysWork_GetWeekday() == WEDNESDAY) {
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            if (SysWork_GetDay() >= system->storyDay + 1) {
                event->chapterScript = CHAPTER_SCRIPT(35, 1, 0);
            }
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(35, 2, 0);
        SysWork_MarkStoryDay();
        return;
    case 3:
        switch (system->partStep) {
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
            event->chapterScript = CHAPTER_SCRIPT(35, 3, 0);
            system->staysUp = 1;
            SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
            return;
        case 4:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(35, 3, 1);
            system->storyChosen = 1;
            return;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 35;
                system->part = 3;
                system->partStep = 4;
                system->dispatchAgain = 1;
                SysWork_SetPlace(0);
                return;
            }
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(35, 3, 2);
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(35, 3, 3);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(35, 3, 4);
            SysWork_MarkStoryDay();
            Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
            SysWork_SetBackgroundVariant(2);
            system->staysUp = 0;
            return;
        }
    }
}
