#include <nitro/mi.h>

extern void *Task_PostLocked(int size, int alignment, int group);

typedef struct {
    char  _pad[0x280];
    int  *values;
} Object3d;

int Object3d_SetTextureMatrixOverride(Object3d *object, int index, int value) {
    if (object->values == 0) {
        object->values = (int *)Task_PostLocked(0x80, 4, 0);
        Fill32(0, object->values, 0x80);
    }
    object->values[index] = value;
    return 1;
}
