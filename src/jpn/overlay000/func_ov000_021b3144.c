#include <nitro/types.h>
#include <nitro/os_format.h>

struct OffsetTable {
    unsigned int *offsets;
    char *base;
};

extern const char *const data_020be688[];
extern const s8 data_ov000_021c72bc[];
extern s8 data_ov000_021c72d0[];
extern const s8 data_ov000_021c72e8[];
extern struct OffsetTable data_ov000_021c9c78;

extern void func_ov000_021b3108(void);
extern void *func_02006bf0(const s8 *path, int alignment, int flags);
extern int func_02006af4(void *arg);

void func_ov000_021b3144(int index) {
    const char *language;
    s8 offsetsPath[32];
    s8 basePath[32];
    s8 fallbackPath[32];

    func_ov000_021b3108();
    language = data_020be688[index];
    OS_SPrintf(offsetsPath, data_ov000_021c72bc, language);
    data_ov000_021c9c78.offsets = func_02006bf0(offsetsPath, 4, 0);
    if (func_02006af4(data_ov000_021c72d0)) {
        OS_SPrintf(basePath, data_ov000_021c72d0, language);
        data_ov000_021c9c78.base = func_02006bf0(basePath, 4, 0);
    } else {
        OS_SPrintf(fallbackPath, data_ov000_021c72e8, language);
        data_ov000_021c9c78.base = func_02006bf0(fallbackPath, 4, 0);
    }
}
