/* Chapter 5. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter5(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetDay() < system->storyDay + 3) {
            return;
        }
        if (Duelist_GetRecord(66, RESULT_WON) < 2) {
            return;
        }
        if (Duelist_GetRecord(65, RESULT_WON) < 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        SysWork_AddMapMark(1);
        event->chapterScript = CHAPTER_SCRIPT(5, 1, 0);
        system->staysUp = 1;
        SysWork_SetMusic(19);
        return;
    case 2:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
                return;
            }
            if (SysWork_GetDuelist() != 1) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(5, 2, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(5, 2, 4);
                if (system->keepStoryDay == 0) {
                    --system->partStep;
                }
                SysWork_MarkStoryDay();
                system->staysUp = 0;
                SysWork_RemoveMapMark(1);
            } else {
                event->chapterScript = CHAPTER_SCRIPT(5, 2, 2);
            }
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(5, 2, 3);
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->partStep = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            SysWork_SetMusic(19);
            return;
        }
        break;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(5, 3, 0);
        return;
    case 4:
        if (Duelist_GetRecord(8, RESULT_WON) < 2) {
            return;
        }
        if (Duelist_GetRecord(9, RESULT_WON) < 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(5, 4, 0);
        SysWork_MarkStoryDay();
        return;
    }
}
