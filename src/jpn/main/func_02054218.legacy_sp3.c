/* func_02054218: r = DArray_GetItem(a0, a2); memcpy(r, a1, a0->f8). legacy_sp3 tier
 * (1.2/sp4). */
#include <runtime/string.h>

extern void *DArray_GetItem(int *array, int index);

void func_02054218(int *a0, void *a1, int a2) {
    void *r = DArray_GetItem(a0, a2);
    memcpy(r, a1, a0[2]);
}
