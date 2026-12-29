/* Chapter 13. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter13(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if ((int)Save_GetSchoolLevel() < 9) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetWeekday() == SATURDAY || SysWork_GetWeekday() == SUNDAY
                || SysWork_GetWeekday() == MONDAY || SysWork_GetWeekday() == TUESDAY) {
            event->chapterScript = CHAPTER_SCRIPT(13, 1, 0);
            system->staysUp = 1;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_MAP) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(13, 2, 0);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        break;
    case 3:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(13, 3, 0);
        system->staysUp = 1;
        SysWork_SetMusic(19);
        MapPlace_Open(MAP_HAUNTED_DORM);
        break;
    case 4:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_HAUNTED_DORM)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(13, 4, 0);
        SysWork_ClearMusic();
        break;
    case 5:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            event->chapterScript = CHAPTER_SCRIPT(13, 5, 0);
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(13, 5, 1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(13, 5, 2);
                if (system->keepStoryDay == 0) {
                    system->part = 5;
                    system->partStep = 5;
                }
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(13, 5, 3);
            SysWork_MarkStoryDay();
            system->staysUp = 0;
            MapPlace_Close(MAP_HAUNTED_DORM);
            break;
        }
        break;
    }
}
