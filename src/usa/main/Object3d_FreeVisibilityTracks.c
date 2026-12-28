#include "../game/object3d.h"

/* Free each block, then the array and the list itself. */
extern void Task_InvokeLocked(void *block);

int Object3d_FreeVisibilityTracks(VisibilityTracks *list) {
    int i;

    if (list) {
        int count = list->count;

        i = 0;
        if (count > 0) {
            do {
                void *block = list->tracks[i];

                if (block) {
                    Task_InvokeLocked(block);
                }
                i++;
            } while (i < count);
        }
        Task_InvokeLocked((void *)list->tracks);
        Task_InvokeLocked((void *)list);
        return 1;
    }
    return 0;
}
