#include "../game/system_work.h"
#include "../game/map_marks.h"

struct SavedSystem;

const MapMark *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return &gMapMarkEntries.entries[idx - 1];
}
