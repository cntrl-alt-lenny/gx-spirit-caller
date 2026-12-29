/* Chapter 2. Its second part closes the place of the first ship. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter2(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 *openPlaces;

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    case 0:
        break;
    case 1:
        event->chapterScript = CHAPTER_SCRIPT(2, 1, 0);
        break;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(2, 2, 0);
        openPlaces = MapPlace_GetBits();
        *openPlaces &= ~PLACE_BIT_FIRST_SHIP;
        break;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(2, 3, 0);
        break;
    case 4:
        event->chapterScript = CHAPTER_SCRIPT(2, 4, 0);
        break;
    case 5:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
            event->chapterScript = CHAPTER_SCRIPT(2, 5, 0);
        }
        break;
    case 6:
        if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP) {
            event->chapterScript = CHAPTER_SCRIPT(2, 6, 0);
        }
        break;
    case 7:
        event->chapterScript = CHAPTER_SCRIPT(2, 7, 0);
        break;
    case 8:
        event->chapterScript = CHAPTER_SCRIPT(2, 8, 0);
        break;
    case 9:
        event->chapterScript = CHAPTER_SCRIPT(2, 9, 0);
        break;
    case 10:
        event->chapterScript = CHAPTER_SCRIPT(2, 10, 0);
        break;
    default:
        break;
    }
}
