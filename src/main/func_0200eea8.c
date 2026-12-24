/* func_0200eea8: allocate a record (Object3d_FindFree), zero its 0x284
 * bytes, copy 0x34 bytes between the caller buffer and the new record,
 * then hand it to func_0200edb8. Null/alloc-fail -> return 0. */

#include <nitro/mi.h>

extern void *Object3d_FindFree(void);
extern int func_0200edb8(void *p);

int func_0200eea8(void *o) {
    void *p = Object3d_FindFree();
    if (p == 0) return 0;
    if (o == 0) return 0;
    Fill32(0, p, 0x284);
    Copy32(o, p, 0x34);
    return func_0200edb8(p);
}
