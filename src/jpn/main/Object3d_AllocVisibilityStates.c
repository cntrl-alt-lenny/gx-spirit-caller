#include "../game/object_animation.h"
#include <nitro/mi.h>

void *Object3d_AllocVisibilityStates(int count) {
    void *entries;
    int size = count << 3;
    entries = Memory_AllocForGroup(size, 4, 0);
    if (entries) {
        Fill32(0, entries, size);
    }
    return entries;
}
