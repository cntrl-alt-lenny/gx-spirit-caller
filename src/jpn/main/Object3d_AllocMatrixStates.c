#include <nitro/mi.h>

extern void *Memory_AllocForGroup(int size, int alignment, int group);

void *Object3d_AllocMatrixStates(int count) {
    void *entries;
    int size = count * 0x18;
    entries = Memory_AllocForGroup(size, 4, 0);
    if (entries) {
        Fill32(0, entries, size);
    }
    return entries;
}
