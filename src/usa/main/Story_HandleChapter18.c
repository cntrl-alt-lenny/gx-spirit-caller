/* Chapter 18. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter18(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->partStep) {
    case 0:
        break;
    case 1:
        system->partStep = 4;
        /* fallthrough */
    case 4:
        if ((int)Save_GetSchoolLevel() >= 11
                && Duelist_GetRecord(15, RESULT_WON) >= 1
                && SysWork_IsWeekday() != 0
                && SysWork_GetTimeSlot() >= 5) {
            SysWork_AddMapMark(7);
            if (system->keepStoryDay == 0) {
                Mail_SendSpecial(8);
            }
        } else {
            SysWork_RemoveMapMark(7);
        }
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(18, 1, 0);
        system->storyChosen = 1;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(18, 1, 4);
            if (system->keepStoryDay == 0) {
                --system->partStep;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(7);
        } else {
            event->chapterScript = CHAPTER_SCRIPT(18, 1, 2);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(18, 1, 3);
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->partStep = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    default:
        break;
    }
}
