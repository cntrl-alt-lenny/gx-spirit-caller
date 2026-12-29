/* Chapter 10. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter10(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            event->chapterScript = CHAPTER_SCRIPT(10, 1, 0);
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP) {
            event->chapterScript = CHAPTER_SCRIPT(10, 2, 0);
        }
        break;
    case 3:
        if (SysWork_GetPlace() == PLACE_ON_MAP(MAP_BLUE_DORM)) {
            event->chapterScript = CHAPTER_SCRIPT(10, 3, 0);
        }
        break;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(10, 4, 0);
        SysWork_SetMusic(19);
        break;
    case 5:
        event->chapterScript = CHAPTER_SCRIPT(10, 5, 0);
        system->staysUp = 1;
        break;
    case 6:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 5;
            /* fallthrough */
        case 5:
            if (SysWork_GetDuelist() != 45) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(10, 6, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            break;
        case 4:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(10, 6, 1);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
            } else {
                event->chapterScript = CHAPTER_SCRIPT(10, 6, 2);
            }
            break;
        case 3:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(10, 6, 3);
            if (system->keepStoryDay == 0) {
                system->part = 5;
                system->partStep = 1;
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(10, 6, 4);
            system->staysUp = 0;
            break;
        }
        break;
    case 7:
        event->chapterScript = CHAPTER_SCRIPT(10, 7, 0);
        SysWork_MarkStoryDay();
        break;
    }
}
