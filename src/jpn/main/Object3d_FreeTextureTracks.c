#include "../game/object3d.h"

extern void Memory_FreeBlock(void *block);

int Object3d_FreeTextureTracks(TextureTracks *list) {
    int i;
    int count;

    if (list != 0) {
        count = list->count;
        for (i = 0; i < count; i++) {
            void *block = list->tracks[i];

            if (block != 0) {
                Memory_FreeBlock(block);
            }
        }
        Memory_FreeBlock(list->tracks);
        Memory_FreeBlock(list);
        return 1;
    }
    return 0;
}
