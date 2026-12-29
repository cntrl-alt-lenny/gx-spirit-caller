/* Chapter 41. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter41(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_CheckFirstShip() == 0) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 1, 0);
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(6);
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_MAP) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 2, 0);
        SysWork_MarkStoryDay();
        break;
    case 3:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 3, 0);
        system->staysUp = 1;
        break;
    case 4:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 4, 0);
        SysWork_AddMapMark(3);
        SysWork_SetMusic(20);
        break;
    case 5:
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 3) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 5, 0);
        SysWork_RemoveMapMark(3);
        SysWork_AddMapMark(2);
        SysWork_ClearMusic();
        break;
    case 6:
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 2) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(41, 6, 0);
        SysWork_RemoveMapMark(2);
        break;
    case 7:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPartOfDay() == PART_OF_DAY_NIGHT) {
                SysWork_AddMapMark(6);
                SAVED_SYSTEM()->northOpen = 1;
            }
            if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
                return;
            }
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 6) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(41, 7, 0);
            system->storyChosen = 1;
            system->staysUp = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(41, 7, 1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(41, 7, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(41, 7, 3);
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(6);
            SAVED_SYSTEM()->northOpen = 0;
            system->staysUp = 0;
            break;
        }
        break;
    }
}
