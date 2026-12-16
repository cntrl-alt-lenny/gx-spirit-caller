#include <nitro/types.h>

extern const s8 data_ov000_021c7318[];
extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern void *func_02006c0c(void *, int, int);

void *func_ov000_021b2f64(const char *name) {
    s8 buffer[32];
    OS_SPrintf(buffer, data_ov000_021c7318, name);
    return func_02006c0c(buffer, 4, 0);
}
