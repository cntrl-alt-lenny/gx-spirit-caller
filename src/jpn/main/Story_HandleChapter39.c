/* Chapter 39. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter39(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_DUEL_ACADEMY)) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(39, 1, 0);
        system->staysUp = 1;
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(39, 2, 0);
        SysWork_AddMapMark(2);
        SysWork_SetMusic(19);
        break;
    case 3:
        if (SysWork_GetPlace() != MAP_EVENT_PLACE) {
            return;
        }
        if (SysWork_GetDuelist() != 2) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(39, 3, 0);
        SysWork_RemoveMapMark(2);
        system->staysUp = 0;
        SysWork_ClearMusic();
        break;
    default:
        break;
    }
}
