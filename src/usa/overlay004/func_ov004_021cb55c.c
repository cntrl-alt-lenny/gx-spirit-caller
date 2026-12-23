#include "../game/ov004_core.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int :24; };
    unsigned char _pad20[4];
    struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; };
} state_t;
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_InvokeLocked(void *p);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02004f3c(int a, char *b, int c, int d, int e, int f);
extern int func_02005488(char *text, int size);
extern state_t data_02102bb0;

void func_ov004_021cb55c(int index, char *text, int width) {
    int size = (width << 4) / 2;
    int buffer = Task_PostLocked((void *)size, 4, 0);
    int x;
    int i;
    MIi_CpuClearFast(0, buffer, size);
    func_02001cec(&data_02102bb0, width / 8, 2);
    int *entry = &data_ov004_0220b2a0.textWidths[index];
    *entry = func_02005488(text, 12);
    x = width / 2 - *entry / 2;
    if (x < 0) x = 0;
    func_02004f3c((int)&data_02102bb0, text, buffer, x, 1, 12);
    DC_FlushRange(buffer, size);
    for (i = 0; i < width / 32; i++) {
        GXS_LoadOBJ(buffer + i * 128, (index * width << 4) / 2 + 0xc80 + i * 256, 128);
        GXS_LoadOBJ(buffer + i * 128 + size / 2, (index * width << 4) / 2 + 0xc80 + (i * 2 + 1) * 128, 128);
    }
    Task_InvokeLocked((void *)buffer);
}
