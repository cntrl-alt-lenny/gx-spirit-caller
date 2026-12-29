/* Chapter 17. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter17(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(17, 1, 0);
        system->staysUp = 1;
        break;
    case 2:
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(17, 2, 0);
        MapPlace_Open(MAP_POWER_PLANT);
        SysWork_SetMusic(19);
        break;
    case 3:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_POWER_PLANT)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(17, 3, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(17, 3, 1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(17, 3, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(17, 3, 3);
            SysWork_MarkStoryDay();
            system->staysUp = 0;
            break;
        }
        break;
    case 4:
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = CHAPTER_SCRIPT(17, 4, 0);
        }
        break;
    }
}
