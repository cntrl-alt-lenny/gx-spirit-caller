#include "../game/ov004_core.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char _pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
extern state_t data_02102bb0;
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_InvokeLocked(void *p);
extern void func_02001cec(state_t *p, int a, int b);
extern int func_02005488(char *text, int size);
extern void func_02004f3c(int a, char *b, int c, int d, int e, int f);


void func_ov004_021d6e34(int slot, char *text, int width) {
    int *measured;
    int buf;
    int x;
    int i;
    int size = (width << 4) / 2;
    buf = Task_PostLocked((void *)size, 4, 0);
    MIi_CpuClearFast(0, (void *)buf, size);
    func_02001cec(&data_02102bb0, width / 8, 2);
    measured = &data_ov004_0220b2a0.textWidths[slot];
    *measured = func_02005488(text, 0xc);
    x = width / 2 - *measured / 2;
    if (x < 0) x = 0;
    func_02004f3c((int)&data_02102bb0, text, buf, x, 1, 0xc);
    DC_FlushRange((void *)buf, size);
    for (i = 0; i < width / 32; i++) {
        GXS_LoadOBJ((void *)(buf + i * 0x80), (slot * width << 4) / 2 + 0xc80 + i * 0x100, 0x80);
        GXS_LoadOBJ((void *)(buf + i * 0x80 + size / 2), (slot * width << 4) / 2 + 0xc80 + (i * 2 + 1) * 0x80, 0x80);
    }
    Task_InvokeLocked((void *)buf);
}
