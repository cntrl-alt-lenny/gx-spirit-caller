#include "../game/object3d.h"

/* Free each block, then the array and the list itself. */
extern void Memory_FreeBlock(void *block);

int Object3d_FreeVisibilityTracks(VisibilityTracks *list) {
    int i;

    if (list) {
        int count = list->count;

        i = 0;
        if (count > 0) {
            do {
                void *block = list->tracks[i];

                if (block) {
                    Memory_FreeBlock(block);
                }
                i++;
            } while (i < count);
        }
        Memory_FreeBlock((void *)list->tracks);
        Memory_FreeBlock((void *)list);
        return 1;
    }
    return 0;
}
