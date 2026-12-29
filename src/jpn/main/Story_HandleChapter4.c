/* Chapter 4. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter4(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (Duelist_GetRecord(13, RESULT_WON) <= 0) {
            return;
        }
        if (Duelist_GetRecord(14, RESULT_WON) <= 0) {
            return;
        }
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = CHAPTER_SCRIPT(4, 1, 0);
        }
        return;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(4, 2, 0);
        return;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(4, 3, 0);
        return;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(4, 4, 0);
        return;
    case 5:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        system->staysUp = 1;
        event->chapterScript = CHAPTER_SCRIPT(4, 5, 0);
        SysWork_SetMusic(19);
        return;
    case 6:
        if (SysWork_GetDuelist() == 66) {
            event->chapterScript = CHAPTER_SCRIPT(4, 6, 0);
        }
        return;
    case 7:
        switch (system->partStep) {
        case 0:
            break;
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetDuelist() != 64) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(4, 7, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(4, 7, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(4, 7, 2);
                return;
            }
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(4, 7, 3);
            system->staysUp = 0;
            return;
        }
        break;
    case 8:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            event->chapterScript = CHAPTER_SCRIPT(4, 8, 0);
        }
        return;
    case 9:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(4, 9, 0);
        SysWork_MarkStoryDay();
        return;
    }
}
