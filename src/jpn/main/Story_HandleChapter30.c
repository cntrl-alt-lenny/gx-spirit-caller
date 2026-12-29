/* Chapter 30. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter30(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ACADEMY) {
            return;
        }
        if (SysWork_GetPlace() != ACADEMY_INFIRMARY) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(30, 1, 0);
        Academy_ClosePlace(ACADEMY_INFIRMARY);
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            event->chapterScript = CHAPTER_SCRIPT(30, 2, 0);
        }
        return;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(30, 3, 0);
        system->staysUp = 1;
        SysWork_SetMusic(20);
        MapPlace_Open(MAP_HAUNTED_DORM);
        return;
    case 4:
        switch (system->partStep) {
        case 1:
            system->partStep = 4;
            /* fallthrough */
        case 4:
            if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_HAUNTED_DORM)) {
                return;
            }
            event->chapterScript = CHAPTER_SCRIPT(30, 4, 0);
            SysWork_ClearMusic();
            system->storyChosen = 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == RESULT_WON) {
                event->chapterScript = CHAPTER_SCRIPT(30, 4, 1);
                return;
            } else {
                event->chapterScript = CHAPTER_SCRIPT(30, 4, 2);
                return;
            }
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(30, 4, 3);
            system->staysUp = 0;
            SysWork_MarkStoryDay();
            MapPlace_Close(MAP_HAUNTED_DORM);
            return;
        }
        return;
    }
}
