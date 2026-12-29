/* Chapter 31. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter31(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if ((int)Save_GetSchoolLevel() < 18) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(31, 1, 0);
        SysWork_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
        system->staysUp = 1;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(31, 2, 0);
        Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        if (SysWork_GetDay() >= system->storyDay + 1) {
            event->chapterScript = CHAPTER_SCRIPT(31, 3, 0);
        }
        return;
    case 4:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(31, 4, 0);
        system->staysUp = 1;
        SysWork_SetMusic(19);
        MapPlace_Open(MAP_HAUNTED_DORM);
        return;
    case 5:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_HAUNTED_DORM)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(31, 5, 0);
        SysWork_ClearMusic();
        return;
    case 6:
        switch (system->partStep) {
        case 1:
            system->partStep = 6;
            /* fallthrough */
        case 6:
            event->chapterScript = CHAPTER_SCRIPT(31, 6, 0);
            system->storyChosen = 1;
            return;
        case 5:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(31, 6, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(31, 6, 2);
                return;
            }
        case 4:
            event->chapterScript = CHAPTER_SCRIPT(31, 6, 3);
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(31, 6, 4);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(31, 6, 5);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(31, 6, 6);
            system->staysUp = 0;
            SysWork_MarkStoryDay();
            MapPlace_Close(MAP_HAUNTED_DORM);
            return;
        }
        break;
    case 7:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fallthrough */
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(31, 7, 0);
            SysWork_OpenPlace(ACADEMY_CHANCELLORS_OFFICE);
            system->staysUp = 1;
            return;
        case 2:
            if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
                return;
            }
            if (SysWork_GetPlace() != ACADEMY_CHANCELLORS_OFFICE) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(31, 7, 1);
            SysWork_AddMapMark(4);
            Academy_ClosePlace(ACADEMY_CHANCELLORS_OFFICE);
            system->staysUp = 0;
            return;
        }
        return;
    }
}
