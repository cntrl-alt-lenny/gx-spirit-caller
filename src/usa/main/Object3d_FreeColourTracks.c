#include "../game/object3d.h"

/* Free the cells of each entry before releasing the list and its owner. */
extern void Task_InvokeLocked(void *block);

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
                    Task_InvokeLocked(cell);
                }
            }
            if (group->tracks[i]->curves != 0) {
                Task_InvokeLocked(group->tracks[i]->curves);
            }
            if (group->tracks[i] != 0) {
                Task_InvokeLocked(group->tracks[i]);
            }
        }
        Task_InvokeLocked(group->tracks);
        Task_InvokeLocked(group);
        return 1;
    }
    return 0;
}
