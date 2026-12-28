#include "../game/system_calls.h"

extern u32 Story_GetChapterPartLimit(int idx);      /* last part of this chapter */

/* Moves the story on, when a script of it is loaded. While more than two steps of the part are
 * left it takes one off. Otherwise partStep goes back to 1 and, only if unk928 is 0, the story goes
 * the given number of parts forward, or to the next chapter. */
void Story_Advance(u32 parts) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 limit = Story_GetChapterPartLimit(system->chapter);

    if (system->partStep > 2) {
        system->partStep = system->partStep - 1;
    } else {
        system->partStep = 1;
        if (system->unk928 == 0) {
            u32 next = system->part + parts;

            if (next <= limit) {
                system->part = next;
            } else {
                Story_AddChapters(1);
                system->part = 1;
            }
        }
    }
    system->unk8d8 = 1;
}
