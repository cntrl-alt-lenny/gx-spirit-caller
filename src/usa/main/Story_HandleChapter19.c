/* Chapter 19. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter19(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    default:                                /* first, to match */
        return;
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = CHAPTER_SCRIPT(19, 1, 0);
        }
        return;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(19, 2, 0);
        SysWork_SetMusic(19);
        system->staysUp = 1;
        return;
    case 3:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 5;
            /* fallthrough */
        case 5:
            if (SysWork_GetDuelist() == 15) {
                event->chapterScript = CHAPTER_SCRIPT(19, 3, 0);
            }
            break;
        case 4:
            event->chapterScript = CHAPTER_SCRIPT(19, 3, 1);
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(19, 3, 5);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                system->staysUp = 0;
                SysWork_ClearMusic();
            } else {
                event->chapterScript = CHAPTER_SCRIPT(19, 3, 3);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(19, 3, 4);
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->partStep = 6;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            break;
        default:
            break;
        }
    }
}
