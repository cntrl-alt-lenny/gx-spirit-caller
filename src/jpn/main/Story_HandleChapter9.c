/* Chapter 9. A menu in its script can skip the duel and move on to chapter 10. */
#include "../game/ov000_core.h"
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter9(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->partStep) {
    case 0:
        break;
    case 1:
        system->partStep = 4;
        /* fallthrough */
    case 4:
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_YELLOW_DORM)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(9, 1, 0);
        system->storyChosen = 1;
        break;
    case 3:
        if (Ov000_GetMenuChoice() == 2) {
            system->chapter = 10;
            system->part = 1;
            system->partStep = 1;
            system->dispatchAgain = 1;
            break;
        }
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(9, 1, 1);
        } else {
            event->chapterScript = CHAPTER_SCRIPT(9, 1, 2);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(9, 1, 3);
        break;
    default:
        break;
    }
}
