/* Chapter 38. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter38(StoryRequest *event) {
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
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(38, 1, 0);
        system->storyChosen = 1;
        return;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(38, 1, 4);
            if (system->keepStoryDay == 0) {
                --system->partStep;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(7);
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(38, 1, 2);
        return;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(38, 1, 3);
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->partStep = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        return;
    }
}
