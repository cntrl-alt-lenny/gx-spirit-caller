#include <nitro/mi.h>

extern void *Task_PostLocked(int size, int alignment, int group);

void *Object3d_AllocVisibilityStates(int count) {
    void *entries;
    int size = count << 3;
    entries = Task_PostLocked(size, 4, 0);
    if (entries) {
        Fill32(0, entries, size);
    }
    return entries;
}
