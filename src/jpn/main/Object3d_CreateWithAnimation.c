/* Object3d_CreateWithAnimation: like Object3d_Create but a flag (a2==1) gates the
 * Object3d_Activate dispatch, and on a non-null result with a non-null
 * src it records the src pointer @0x98 and the flag @0x9c. */
#include <nitro/mi.h>

extern void *Object3d_FindFree(void);
extern void *Object3d_Activate(void *p);

void *Object3d_CreateWithAnimation(void *o, void *src, int flag) {
    void *p = Object3d_FindFree();

    if (p == 0) {
        return 0;
    }
    if (o == 0) {
        return 0;
    }
    Fill32(0, p, 0x284);
    Copy32(o, p, 0x34);
    if (flag == 1) {
        char *r = Object3d_Activate(p);

        if (r != 0 && src != 0) {
            *(void **)(r + 0x98) = src;
            *(int *)(r + 0x9c) = flag;
        }
        return r;
    }
    return 0;
}
