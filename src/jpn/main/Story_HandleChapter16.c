/* Chapter 16. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter16(StoryRequest *event) {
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
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 1) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(16, 1, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(16, 1, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(16, 1, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(16, 1, 3);
            if (system->keepStoryDay == 0) {
                system->part = 1;
                system->partStep = 5;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            break;
        }
        break;
    case 2:
        if (SysWork_GetDuelist() != 4) {
            return;
        }
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_LIGHT_HOUSE)) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetWeekday() == THURSDAY) {
            return;
        }
        if (SysWork_GetWeekday() == FRIDAY) {
            return;
        }
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(16, 2, 0);
        SysWork_MarkStoryDay();
        break;
    }
}
