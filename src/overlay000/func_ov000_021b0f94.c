#include <nitro/types.h>

typedef struct {
    const s8 *path[13];
} Formats;

typedef struct {
    const s8 *path[6];
} SpecialFormats;

extern const Formats data_ov000_021b5764;
extern const SpecialFormats data_ov000_021b572c;
extern const s8 data_ov000_021b68d0[];
extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern int func_02006b10(void *arg);
extern char *func_020aadf8(char *dst, const char *src);
extern void func_ov000_021b0f3c(int *, int *, int *);

void func_ov000_021b0f94(int id, int number, int variant, int mode, s8 *buffer, int group) {
    Formats formats = data_ov000_021b5764;
    SpecialFormats special = data_ov000_021b572c;
    int base = group * 3;

    switch (mode) {
    case 1:
    case 2:
    case 3:
        func_020aadf8((char *)buffer, (const char *)special.path[mode]);
        break;
    case 4:
    case 5:
        OS_SPrintf(buffer, special.path[mode], number, variant);
        break;
    default:
        func_ov000_021b0f3c(&id, &number, &variant);
        if (id == 0xff) {
            OS_SPrintf(buffer, data_ov000_021b68d0);
            break;
        }
        OS_SPrintf(buffer, formats.path[base + (number > 99)], number, variant + 10);
        if (func_02006b10(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 2 + (number > 99)], number, variant + 10);
        if (func_02006b10(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 4 + (number > 99)], number, id, variant + 10);
        if (func_02006b10(buffer)) break;
        OS_SPrintf(buffer, formats.path[base + 6 + (number > 99)], number, id);
        break;
    }

    if (!func_02006b10(buffer)) {
        OS_SPrintf(buffer, formats.path[base], 1, 10);
    }
}
