#include "../game/map_marks.h"

struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

const MapMark *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return &gMapMarkEntries.entries[idx - 1];
}
