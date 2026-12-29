/* Chapter 3. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter3(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fallthrough */
        case 3:
            if (SysWork_IsWeekday() != 0) {
                if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
                    if (SysWork_GetTimeSlot() == 0) {
                        event->chapterScript = CHAPTER_SCRIPT(3, 1, 0);
                    }
                }
            }
            break;
        case 2:
            if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP) {
                event->chapterScript = CHAPTER_SCRIPT(3, 1, 1);
            }
            break;
        }
        break;
    case 2:
        if (SysWork_GetPlace() == PLACE_ON_MAP(MAP_LIGHT_HOUSE)) {
            if (SysWork_GetDuelist() == 4) {
                event->chapterScript = CHAPTER_SCRIPT(3, 2, 0);
            }
        }
        break;
    case 3:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fallthrough */
        case 3:
            if ((int)Save_GetSchoolLevel() >= 4) {
                if (SysWork_GetPartOfDay() == PART_OF_DAY_NIGHT) {
                    if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_SLEEP) {
                        event->chapterScript = CHAPTER_SCRIPT(3, 3, 0);
                        system->storyChosen = 1;
                    }
                }
            }
            break;
        case 2:
            if (system->storyChosen == 0) {
                if (SysWork_GetDuelResult() == RESULT_WON) {
                    event->chapterScript = CHAPTER_SCRIPT(3, 3, 1);
                } else {
                    event->chapterScript = CHAPTER_SCRIPT(3, 3, 2);
                }
            }
            break;
        }
        break;
    case 4:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            if (SysWork_GetTimeSlot() == 0) {
                if (SysWork_IsMondayToThursday() != 0) {
                    event->chapterScript = CHAPTER_SCRIPT(3, 4, 0);
                }
            }
        }
        break;
    case 5:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP) {
            event->chapterScript = CHAPTER_SCRIPT(3, 5, 0);
        }
        break;
    case 6:
        event->chapterScript = CHAPTER_SCRIPT(3, 6, 0);
        break;
    }
}
