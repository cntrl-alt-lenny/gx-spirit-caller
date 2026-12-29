/* Chapter 43. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter43(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        system->staysUp = 1;
        event->chapterScript = CHAPTER_SCRIPT(43, 1, 0);
        break;
    case 2:
        if (SysWork_GetDuelist() != 74) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(43, 2, 0);
        SysWork_AddMapMark(6);
        SAVED_SYSTEM()->northOpen = 1;
        SysWork_SetMusic(20);
        break;
    case 3:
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
            if (SysWork_GetDuelist() != 6) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(43, 3, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(43, 3, 1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(43, 3, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(43, 3, 3);
            SysWork_RemoveMapMark(6);
            SysWork_MarkStoryDay();
            system->staysUp = 0;
            SAVED_SYSTEM()->northOpen = 0;
            break;
        }
        break;
    }
}
