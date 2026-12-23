#include <nitro/types.h>
#include <nitro/os_format.h>
#include <runtime/string.h>

typedef struct {
    const s8 *path[13];
} Formats;

typedef struct {
    const s8 *path[6];
} SpecialFormats;

extern const Formats data_ov000_021b5670;
extern const SpecialFormats data_ov000_021b5638;
extern const s8 data_ov000_021b67f0[];
extern int func_02006af4(void *arg);
extern void func_ov000_021b0e50(int *, int *, int *);

void func_ov000_021b0ea8(int id, int number, int variant, int mode, s8 *buffer, int group) {
    Formats formats = data_ov000_021b5670;
    SpecialFormats special = data_ov000_021b5638;
    int base = group * 3;

    switch (mode) {
    case 1:
    case 2:
    case 3:
        strcpy((char *)buffer, (const char *)special.path[mode]);
        break;
    case 4:
    case 5:
        OS_SPrintf(buffer, special.path[mode], number, variant);
        break;
    default:
        func_ov000_021b0e50(&id, &number, &variant);
        if (id == 0xff) {
            OS_SPrintf(buffer, data_ov000_021b67f0);
            break;
        }
        OS_SPrintf(buffer, formats.path[base + (number > 99)], number, variant + 10);
        if (func_02006af4(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 2 + (number > 99)], number, variant + 10);
        if (func_02006af4(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 4 + (number > 99)], number, id, variant + 10);
        if (func_02006af4(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 6 + (number > 99)], number, id);
        break;
    }

    if (!func_02006af4(buffer)) {
        OS_SPrintf(buffer, formats.path[base], 1, 10);
    }
}
