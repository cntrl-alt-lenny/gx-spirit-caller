#include <nitro/types.h>
typedef struct { char pad[0xb88]; int mode; } GameState;
extern GameState data_02103fcc;
extern s8 data_ov002_022cca44[], data_ov002_022cca48[], data_ov002_022cca50[], data_ov002_022cca70[], data_ov002_022cca78[];
extern s32 OS_SPrintf(s8 *buffer, const s8 *format, ...);
extern void *func_02006bf0(const char *name, int heap, int flag);
extern void *func_0201d6e4(void *self);
extern void func_0209445c(int *src, int *dst, unsigned int count);
extern void Task_Invoke(void *p);
void func_ov002_022b3494(void *self, int kind, int unused2) {
    s8 name[32];
    s8 *part = 0;
    void *task;
    int y;
    int x;
    char *src;
    if (data_02103fcc.mode == 3) {
        switch (kind) {
        case 1: part = data_ov002_022cca44; break;
        case 2: case 3: part = data_ov002_022cca48; break;
        }
        OS_SPrintf(name, data_ov002_022cca50, part);
    } else {
        switch (kind) {
        case 1: part = data_ov002_022cca44; break;
        case 2: part = data_ov002_022cca48; break;
        case 3: part = data_ov002_022cca70; break;
        }
        OS_SPrintf(name, data_ov002_022cca78, part);
    }
    task = func_02006bf0((char *)name, 4, 0);
    src = func_0201d6e4(task);
    for (y = 0; y < 12; y++) {
        for (x = 0; x < 7; x++) {
            func_0209445c((int *)(src + (x * 12 + y) * 128), (int *)(0x6400000 + (y * 7 + x) * 128) + 0x11e0, 128);
        }
    }
    Task_Invoke(task);
}




