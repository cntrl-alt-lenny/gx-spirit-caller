#include <nitro/mi.h>

typedef struct {
    char pad[0x60];
    unsigned int active : 1;
    unsigned int rest : 31;
    char pad2[0x220];
} Object3d;

typedef struct {
    char pad[0xc];
    int count;
    int pad10;
    Object3d *objects;
} List_0200ed48;

extern List_0200ed48 gObject3dState;

Object3d *Object3d_FindFree(void) {
    int i = 0;
    Object3d *object;
    int count = gObject3dState.count;
    Object3d *objects;

    if (count > 0) {
        objects = gObject3dState.objects;
        object = objects;
        do {
            if (object->active == 0) {
                Fill32(0, &objects[i], 0x284);
                return &gObject3dState.objects[i];
            }
            i++;
            object++;
        } while (i < count);
    }
    return 0;
}
