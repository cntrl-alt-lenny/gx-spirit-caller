/* Chapter 11. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter11(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->partStep) {
    default:                                /* first, to match */
        return;
    case 1:
        system->partStep = 3;
        /* fallthrough */
    case 3:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(11, 1, 0);
        system->storyChosen = 1;
        return;
    case 2:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(11, 1, 2);
        } else {
            event->chapterScript = CHAPTER_SCRIPT(11, 1, 1);
        }
        return;
    }
}
