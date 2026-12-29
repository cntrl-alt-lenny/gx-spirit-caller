/* Chapter 6. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter6(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        system->staysUp = 1;
        event->chapterScript = CHAPTER_SCRIPT(6, 1, 0);
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(11);
        return;
    case 2:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_GIRLS_DORM)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(6, 2, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(6, 2, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                system->staysUp = 0;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(6, 2, 2);
            }
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(6, 2, 3);
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->partStep = 5;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 3:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            event->chapterScript = CHAPTER_SCRIPT(6, 2, 5);
        }
        return;
    }
}
