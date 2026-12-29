/* Chapter 27. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter27(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(27, 1, 0);
        Academy_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
        system->staysUp = 1;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(27, 2, 0);
        Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
        MapPlace_Open(MAP_COLISEUM);
        return;
    case 3:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_COLISEUM)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(27, 3, 0);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        return;
    case 4:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_COLISEUM)) {
                return;
            }
            if (SysWork_GetDay() < system->storyDay + 1) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(27, 4, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(27, 4, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(27, 4, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(27, 4, 3);
            MapPlace_Close(MAP_COLISEUM);
            return;
        }
        return;
    }
}
