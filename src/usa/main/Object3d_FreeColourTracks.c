#include "../game/object3d.h"

/* Free the cells of each entry before releasing the list and its owner. */
extern void Memory_FreeBlock(void *block);

int Object3d_FreeColourTracks(ColourTracks *group) {
    int i;
    int j;
    int count;

    if (group != 0) {
        count = group->count;
        for (i = 0; i < count; i++) {
            for (j = 0; j < COLOUR_CURVES; j++) {
                void *cell = group->tracks[i]->curves[j];

                if (cell != 0) {
                    Memory_FreeBlock(cell);
                }
            }
            if (group->tracks[i]->curves != 0) {
                Memory_FreeBlock(group->tracks[i]->curves);
            }
            if (group->tracks[i] != 0) {
                Memory_FreeBlock(group->tracks[i]);
            }
        }
        Memory_FreeBlock(group->tracks);
        Memory_FreeBlock(group);
        return 1;
    }
    return 0;
}
