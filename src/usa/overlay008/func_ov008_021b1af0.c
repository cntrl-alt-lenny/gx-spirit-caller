#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <runtime/string.h>
#include <nitro/g2.h>

typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { unsigned int pad; unsigned int mode:3; unsigned int:29; } Mode;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001e74(Dims02001e94 *p, unsigned short *dst, int val, int shift);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern int func_02005488(char *, int);
extern char *func_0202c06c(int id);
extern char data_02102bb0[];
extern Mode data_02104e6c;
extern int *data_ov008_021b25ec;
extern char data_ov008_021b25f0[];
extern char data_ov008_021b25f4[];
void func_ov008_021b1af0(void) {
    char buf[64];
    int base;
    int x;
    base = G2_GetBG2CharPtr() + 0xa20;
    MIi_CpuClearFast(0, (void *)(base + 0x1000), 0x880);
    OS_SPrintf((signed char *)buf, func_0202c06c(0x1c8), data_ov008_021b25ec[5]);
    if (data_ov008_021b25ec[5] >= 100) {
        strcat(buf, data_02104e6c.mode == 0 ? data_ov008_021b25f0 : data_ov008_021b25f4);
    }
    x = 0xf8 - func_02005488(buf, 12);
    if (x < 0) x = 0;
    func_02001cec((state_t *)data_02102bb0, 0x20, 2);
    func_0200506c((int)data_02102bb0, buf, base + 0x1000, x, 2, 12);
    func_02001e74((Dims02001e94 *)data_02102bb0, (unsigned short *)((char *)G2_GetBG2ScrPtr() + 0x580), 0xd1, 1);
}
