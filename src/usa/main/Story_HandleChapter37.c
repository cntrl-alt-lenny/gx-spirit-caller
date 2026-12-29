/* Chapter 37. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter37(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->partStep) {
    case 1:
        system->partStep = 4;
        /* fallthrough */
    case 4:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_MAP) {
            return;
        }
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_RED_DORM)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(37, 1, 0);
        system->storyChosen = 1;
        return;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(37, 1, 1);
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(37, 1, 2);
        return;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(37, 1, 3);
        SysWork_MarkStoryDay();
        SysWork_AddMapMark(7);
        return;
    }
}
