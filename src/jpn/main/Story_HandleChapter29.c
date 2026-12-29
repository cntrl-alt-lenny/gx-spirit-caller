/* Chapter 29. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter29(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() >= system->storyDay + 1) {
            event->chapterScript = CHAPTER_SCRIPT(29, 1, 0);
        }
        return;
    case 2:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_LIGHT_HOUSE)) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(29, 2, 0);
        system->staysUp = 1;
        return;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(29, 3, 0);
        return;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(29, 4, 0);
        return;
    case 5:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            event->chapterScript = CHAPTER_SCRIPT(29, 5, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(29, 5, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(29, 5, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(29, 5, 3);
            system->staysUp = 0;
            SysWork_MarkStoryDay();
            return;
        }
        break;
    case 6:
        event->chapterScript = CHAPTER_SCRIPT(29, 6, 0);
        SysWork_OpenPlace(ACADEMY_INFIRMARY);
        return;
    }
}
