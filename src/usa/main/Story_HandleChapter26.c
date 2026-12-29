/* Chapter 26. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter26(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 2) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(26, 1, 0);
        Academy_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
        system->staysUp = 1;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(26, 2, 0);
        Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
        SysWork_SetMusic(19);
        return;
    case 3:
        if (SysWork_GetPartOfDay() == PART_OF_DAY_NIGHT) {
            SysWork_AddMapMark(1);
        } else {
            SysWork_RemoveMapMark(1);
        }
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 1) {
            return;
        }
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(26, 3, 0);
        SysWork_RemoveMapMark(1);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        SysWork_ClearMusic();
        MapPlace_Open(MAP_OLD_CASTLE);
        return;
    case 4:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_OLD_CASTLE)) {
                return;
            }
            if (SysWork_GetDay() < system->storyDay + 1) {
                return;
            }
            if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(26, 4, 0);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(26, 4, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(26, 4, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(26, 4, 3);
            SysWork_MarkStoryDay();
            MapPlace_Close(MAP_OLD_CASTLE);
            return;
        }
        return;
    }
}
