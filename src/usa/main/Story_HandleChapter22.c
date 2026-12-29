/* Chapter 22. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter22(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        if (system->part == 2) {
            event->chapterScript = CHAPTER_SCRIPT(22, 2, 0);
        }
        return;
    }
    switch (system->partStep) {
    case 0:
        break;
    case 1:
        system->partStep = 4;
        /* fallthrough */
    case 4:
        if (SysWork_GetDay() >= system->storyDay + 2) {
            if (SysWork_GetTimeSlot() >= 5) {
                SysWork_AddMapMark(5);
            } else {
                SysWork_RemoveMapMark(5);
            }
            if (system->keepStoryDay == 0) {
                Mail_SendSpecial(9);
            }
        }
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(22, 1, 0);
        system->storyChosen = 1;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(22, 1, 4);
            if (system->keepStoryDay == 0) {
                --system->partStep;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
        } else {
            event->chapterScript = CHAPTER_SCRIPT(22, 1, 2);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(22, 1, 3);
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->partStep = 5;
        }
        break;
    }
}
