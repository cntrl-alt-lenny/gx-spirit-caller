/* Object3d_CreateChild: allocate+zero+copy a record, then for each of two
 * pending-task slots (@0x18,@0x1c) invoke and clear it, stash a2 @0x27c,
 * and finalize via Object3d_Activate. Returns the edb8 result. */
#include <nitro/mi.h>

extern void Task_InvokeLocked(void *block);
extern void *Object3d_FindFree(void);
extern void *Object3d_Activate(void *p);

void *Object3d_CreateChild(void *model, void *parent) {
    void **object = Object3d_FindFree();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    Fill32(0, object, 0x284);
    Copy32(model, object, 0x34);
    if (object[0x18 / 4] != 0) {
        Task_InvokeLocked(object[0x18 / 4]);
        object[0x18 / 4] = 0;
    }
    if (object[0x1c / 4] != 0) {
        Task_InvokeLocked(object[0x1c / 4]);
        object[0x1c / 4] = 0;
    }
    object[0x27c / 4] = parent;
    return Object3d_Activate(object);
}
