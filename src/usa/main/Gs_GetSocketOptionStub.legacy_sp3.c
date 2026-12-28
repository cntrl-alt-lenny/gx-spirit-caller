#include <nitro/mi.h>

extern int Gs_CheckSocketResult(int result, int fallback);

/* Reads no socket option: the value is always filled with 0, and the result is success. */
int Gs_GetSocketOptionStub(int socket, int level, int option, void *value, int *size) {
    MI_CpuFill8(value, 0, *size);
    return Gs_CheckSocketResult(0, -1);
}
