#include "../game/story_chapters.h"
#include "../game/duelist_spots.h"

DuelistSpot *DuelistSpot_Find(int duelist) {
    int chapter = Story_GetChapter();
    int part = Story_GetPart();
    unsigned int i;
    DuelistSpot *entry = &gDuelistSpots.entry;

    for (i = 0; i < 1; i++, entry++) {
        if (entry->chapter == chapter && entry->part == part && entry->duelist == duelist) {
            return entry;
        }
    }
    return 0;
}
