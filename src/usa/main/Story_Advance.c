#include "../game/system_calls.h"

extern u32 Story_GetChapterPartLimit(int idx);    /* last part of this chapter */

void Story_Advance(u32 parts) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 limit = Story_GetChapterPartLimit(system->chapter);

    if (system->unk924 > 2) {
        system->unk924 = system->unk924 - 1;
    } else {
        system->unk924 = 1;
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
    system->flags8d8 = (system->flags8d8 & ~1) | 1;
}
