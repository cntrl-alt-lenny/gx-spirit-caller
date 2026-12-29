/* Chapter 25. Its first part opens the northern part of the map for its duel. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter25(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetDuelist() != 1) {
                break;
            }
            if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
                break;
            }
            event->chapterScript = CHAPTER_SCRIPT(25, 1, 0);
            system->storyChosen = 1;
            SAVED_SYSTEM()->northOpen = 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                break;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(25, 1, 1);
                break;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(25, 1, 2);
                break;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(25, 1, 3);
            SAVED_SYSTEM()->northOpen = 0;
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(25, 2, 0);
        system->staysUp = 0;
        SysWork_MarkStoryDay();
        return;
    }
}
