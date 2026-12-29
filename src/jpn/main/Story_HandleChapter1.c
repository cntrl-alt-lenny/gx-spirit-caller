/* Chapter 1. Its first part opens the place of the first ship. */
#include "../game/story_chapters.h"
#include "../game/system_calls.h"

void Story_HandleChapter1(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 *openPlaces;

    if (system->chapterEnabled == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        switch (system->partStep) {
        case 1:
            system->partStep = 3;
            /* fall through */
        case 3:
            event->chapterScript = CHAPTER_SCRIPT(1, 1, 0);
            return;
        case 2:
            event->chapterScript = CHAPTER_SCRIPT(1, 1, 1);
            openPlaces = MapPlace_GetBits();
            *openPlaces |= PLACE_BIT_FIRST_SHIP;
            return;
        }
        return;
    case 2:
        event->chapterScript = CHAPTER_SCRIPT(1, 2, 0);
        return;
    case 3:
        event->chapterScript = CHAPTER_SCRIPT(1, 3, 0);
        return;
    }
}
