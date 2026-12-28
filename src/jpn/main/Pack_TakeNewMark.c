#include "../game/scene2d.h"

extern void Pack_UpdateState(int pack);

/* Brings the state of a pack up to date, and returns 1 once for a pack that got the new mark when
 * it came on sale (packs 1 to 4 never do). */
int Pack_TakeNewMark(int pack) {
    SavedPack *entry;

    if (pack > 0) {
        entry = &gSave.packs[pack - 1];
        Pack_UpdateState(pack);
        if (entry->newMark == 1) {
            entry->newMark = 0;
            return 1;
        }
    }
    return 0;
}
