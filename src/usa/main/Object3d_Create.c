/* Object3d_Create: allocate a record (Object3d_FindFree), zero its 0x284
 * bytes, copy 0x34 bytes between the caller buffer and the new record,
 * then hand it to Object3d_Activate. Null/alloc-fail -> return 0. */
#include <nitro/mi.h>

extern void *Object3d_FindFree(void);
extern void *Object3d_Activate(void *p);

void *Object3d_Create(void *model) {
    void *object = Object3d_FindFree();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    Fill32(0, object, 0x284);
    Copy32(model, object, 0x34);
    return Object3d_Activate(object);
}
