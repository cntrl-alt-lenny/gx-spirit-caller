/* The byte after the collection percentage is the new mark. Reading it clears it. */
#include "../game/scene2d.h"

extern SavedPack data_021063d8[]; /* gSave.packs */
extern void Pack_UpdateState(int pack);

int Pack_TakeNewMark(int pack) {
    SavedPack *entry;

    if (pack > 0) {
        entry = &data_021063d8[pack - 1];
        Pack_UpdateState(pack);
        if (entry->unk19 == 1) {
            entry->unk19 = 0;
            return 1;
        }
    }
    return 0;
}
