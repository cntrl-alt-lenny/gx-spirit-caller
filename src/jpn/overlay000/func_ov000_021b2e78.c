#include <nitro/types.h>
#include <nitro/os_format.h>

extern const s8 data_ov000_021c7238[];
extern void *func_02006bf0(void *, int, int);

void *func_ov000_021b2e78(const char *name) {
    s8 buffer[32];
    OS_SPrintf(buffer, data_ov000_021c7238, name);
    return func_02006bf0(buffer, 4, 0);
}
