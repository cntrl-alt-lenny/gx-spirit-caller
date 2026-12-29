/* Chapter 32. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter32(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 4) {
            return;
        }
        SysWork_RemoveMapMark(4);
        SysWork_AddMapMark(2);
        event->chapterScript = CHAPTER_SCRIPT(32, 1, 0);
        return;
    case 2:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(32, 2, 0);
            system->storyChosen = 1;
            system->staysUp = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(32, 2, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(32, 2, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(32, 2, 3);
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->partStep = 5;
            }
            SysWork_SetDuelist(0);
            return;
        }
        break;
    case 3:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(32, 3, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(32, 3, 4);
                MapPlace_Open(MAP_SPIRIT_GATES);
                SysWork_RemoveMapMark(2);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_SetMusic(20);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(32, 3, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(32, 3, 3);
            if (system->keepStoryDay != 0) {
                return;
            }
            system->part = 3;
            system->partStep = 5;
            return;
        }
        return;
    }
}
