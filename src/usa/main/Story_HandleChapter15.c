/* Chapter 15. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter15(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            if (SysWork_GetDay() >= system->storyDay + 3) {
                SysWork_AddMapMark(2);
            }
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            SysWork_RemoveMapMark(2);
            event->chapterScript = CHAPTER_SCRIPT(15, 1, 0);
            if (system->keepStoryDay == 0) {
                system->part = 1;
                system->partStep = 4;
            }
            system->storyChosen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(15, 1, 1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(15, 1, 2);
            }
            break;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(15, 1, 3);
            SysWork_MarkStoryDay();
            break;
        }
        break;
    case 2:
        if (SysWork_GetDay() < system->storyDay + 3) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(15, 2, 0);
        SysWork_AddMapMark(1);
        break;
    }
}
