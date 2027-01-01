#include "game/system_work.h"
#include "game/map_marks.h"

const MapMark *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return &gMapMarkEntries.entries[idx - 1];
}
