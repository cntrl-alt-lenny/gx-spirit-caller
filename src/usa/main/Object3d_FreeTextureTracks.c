#include "../game/object3d.h"

extern void Task_InvokeLocked(void *block);

int Object3d_FreeTextureTracks(TextureTracks *list) {
    int i;
    int count;

    if (list != 0) {
        count = list->count;
        for (i = 0; i < count; i++) {
            void *block = list->tracks[i];

            if (block != 0) {
                Task_InvokeLocked(block);
            }
        }
        Task_InvokeLocked(list->tracks);
        Task_InvokeLocked(list);
        return 1;
    }
    return 0;
}
