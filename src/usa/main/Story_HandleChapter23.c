/* Chapter 23. It opens the place of the first ship for a while; its last part enables the second
 * ship. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter23(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 *openPlaces;

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((int)Save_GetSchoolLevel() >= 15) {
            event->chapterScript = CHAPTER_SCRIPT(23, 1, 0);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(23, 2, 0);
        SysWork_MarkStoryDay();
        break;
    case 3:
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(23, 3, 0);
        SysWork_OpenPlace(ACADEMY_OFFICIAL_FIELD);
        openPlaces = MapPlace_GetBits();
        *openPlaces |= PLACE_BIT_FIRST_SHIP;
        break;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(23, 4, 0);
        system->staysUp = 1;
        break;
    case 5:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_OFFICIAL_FIELD) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(23, 5, 0);
            system->storyChosen = 1;
            openPlaces = MapPlace_GetBits();
            *openPlaces &= ~PLACE_BIT_FIRST_SHIP;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(23, 5, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                system->staysUp = 0;
                Academy_ClosePlace(ACADEMY_OFFICIAL_FIELD);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(23, 5, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(23, 5, 3);
            if (system->keepStoryDay == 0) {
                system->part = 5;
                system->partStep = 5;
            }
            break;
        }
        break;
    case 6:
        event->chapterScript = CHAPTER_SCRIPT(23, 6, 0);
        SysWork_MarkStoryDay();
        SysWork_SetBackgroundVariant(1);
        SysWork_SetSecondShipEnabled(1);
        break;
    }
}
