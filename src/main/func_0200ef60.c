/* func_0200ef60: allocate+zero+copy a record, then for each of two
 * pending-task slots (@0x18,@0x1c) invoke and clear it, stash a2 @0x27c,
 * and finalize via func_0200edb8. Returns the edb8 result. */

#include <nitro/mi.h>

extern void Task_InvokeLocked(void *t);
extern void *Object3d_FindFree(void);
extern int func_0200edb8(void *p);

int func_0200ef60(void *o, int a2) {
    int *p = (int *)Object3d_FindFree();
    if (p == 0) return 0;
    if (o == 0) return 0;
    Fill32(0, p, 0x284);
    Copy32(o, p, 0x34);
    if (p[0x18 / 4] != 0) {
        Task_InvokeLocked((void *)p[0x18 / 4]);
        p[0x18 / 4] = 0;
    }
    if (p[0x1c / 4] != 0) {
        Task_InvokeLocked((void *)p[0x1c / 4]);
        p[0x1c / 4] = 0;
    }
    p[0x27c / 4] = a2;
    return func_0200edb8(p);
}
