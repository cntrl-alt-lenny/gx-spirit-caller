#include "../game/map_marks.h"

struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

char *MapMark_GetEntry(int idx) {
    (void)GetSystemWork();
    return (char *)gMapMarkEntries.entries + (idx - 1) * 6;
}
