/* Chapter 20. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter20(StoryRequest *event) {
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
        system->partStep = 5;
        /* fallthrough */
    case 5:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 2) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(20, 1, 0);
        SysWork_AddMapMark(5);
        system->staysUp = 1;
        break;
    case 4:
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(20, 1, 1);
        system->storyChosen = 1;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == RESULT_WON) {
            event->chapterScript = CHAPTER_SCRIPT(20, 1, 4);
            if (system->keepStoryDay == 0) {
                --system->partStep;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
            system->staysUp = 0;
        } else {
            event->chapterScript = CHAPTER_SCRIPT(20, 1, 2);
        }
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(20, 1, 3);
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->partStep = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    }
}
