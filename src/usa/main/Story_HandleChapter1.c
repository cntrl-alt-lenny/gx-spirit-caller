/* Chapter 1. Its first part opens the place of the first ship. */
#include "../game/system_calls.h"

void Story_HandleChapter1(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int part;
    int step;
    u32 *openPlaces;

    if (system->chapterEnabled == 0) {
        return;
    }

    part = system->part;
    if (part == 1) {
        goto part1;
    }
    if (part == 2) {
        goto part2;
    }
    if (part == 3) {
        event->chapterScript = CHAPTER_SCRIPT(1, 3, 0);
    }
    return;

part1:
    step = system->partStep;
    if (step == 1) {
        goto step1;
    }
    if (step == 2) {
        goto step2;
    }
    if (step == 3) {
        goto step3;
    }
    return;

step1:
    system->partStep = 3;
step3:
    event->chapterScript = CHAPTER_SCRIPT(1, 1, 0);
    return;

step2:
    event->chapterScript = CHAPTER_SCRIPT(1, 1, 1);
    openPlaces = MapPlace_GetBits();
    *openPlaces |= PLACE_BIT_FIRST_SHIP;
    return;

part2:
    event->chapterScript = CHAPTER_SCRIPT(1, 2, 0);
}
