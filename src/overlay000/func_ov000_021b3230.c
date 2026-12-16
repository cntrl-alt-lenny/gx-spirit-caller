#include <nitro/types.h>

struct OffsetTable {
    unsigned int *offsets;
    char *base;
};

extern const char *const data_020be77c[];
extern const s8 data_ov000_021c739c[];
extern s8 data_ov000_021c73b0[];
extern const s8 data_ov000_021c73c8[];
extern struct OffsetTable data_ov000_021c9d58;

extern void func_ov000_021b31f4(void);
extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern void *func_02006c0c(const s8 *path, int alignment, int flags);
extern int func_02006b10(void *arg);

void func_ov000_021b3230(int index) {
    const char *language;
    s8 offsetsPath[32];
    s8 basePath[32];
    s8 fallbackPath[32];

    func_ov000_021b31f4();
    language = data_020be77c[index];
    OS_SPrintf(offsetsPath, data_ov000_021c739c, language);
    data_ov000_021c9d58.offsets = func_02006c0c(offsetsPath, 4, 0);
    if (func_02006b10(data_ov000_021c73b0)) {
        OS_SPrintf(basePath, data_ov000_021c73b0, language);
        data_ov000_021c9d58.base = func_02006c0c(basePath, 4, 0);
    } else {
        OS_SPrintf(fallbackPath, data_ov000_021c73c8, language);
        data_ov000_021c9d58.base = func_02006c0c(fallbackPath, 4, 0);
    }
}
