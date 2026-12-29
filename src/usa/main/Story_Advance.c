#include "../game/story_chapters.h"
#include "../game/system_calls.h"

/* Story_GetChapterPartLimit  last part of this chapter */

/* Count down the scripts in this part. At the last step, holdPart keeps the current part
 * even when the requested advance would start a new chapter. */
void Story_Advance(u32 parts) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 limit = Story_GetChapterPartLimit(system->chapter);

    if (system->partStep > 2) {
        system->partStep = system->partStep - 1;
    } else {
        system->partStep = 1;
        if (system->holdPart == 0) {
            u32 next = system->part + parts;

            if (next <= limit) {
                system->part = next;
            } else {
                Story_AddChapters(1);
                system->part = 1;
            }
        }
    }
    system->chapterEnabled = 1;
}
