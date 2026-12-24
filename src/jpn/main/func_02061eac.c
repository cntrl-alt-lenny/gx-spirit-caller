#include <nitro/types.h>

extern void GsMem_Free(void *);
extern void func_020540d4(void *);

void func_02061eac(void *a0) {
    u8 *p = (u8 *)a0;
    if (*(void **)(p + 0x38) != NULL) GsMem_Free(*(void **)(p + 0x38));
    if (*(void **)(p + 0x44) != NULL) GsMem_Free(*(void **)(p + 0x44));
    if (*(void **)(p + 0x50) != NULL) GsMem_Free(*(void **)(p + 0x50));
    if (*(void **)(p + 0x5c) != NULL) func_020540d4(*(void **)(p + 0x5c));
    if (*(void **)(p + 0x60) != NULL) func_020540d4(*(void **)(p + 0x60));
    if (*(void **)(p + 0x98) != NULL) func_020540d4(*(void **)(p + 0x98));
    if (*(void **)(p + 0x9c) != NULL) func_020540d4(*(void **)(p + 0x9c));
    GsMem_Free(a0);
}
