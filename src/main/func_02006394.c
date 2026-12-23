#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

extern void OS_Init(void);
extern void OS_InitAlarm(void);
extern void func_0208c840(void);
extern void GX_Init(void);
/* This caller supplies no argument although the C thunk takes a pointer. */
extern void func_02005ee0(void);
extern void func_020062cc(void);
extern void FS_Init(int);
extern unsigned int OS_GetArenaLo(unsigned int);
extern unsigned int OS_GetArenaHi(unsigned int);
extern void func_0200a994(void);
extern void func_02006950(void);
extern int func_02034a48(void);
extern void func_020318b8(void);
extern void func_0203192c(void *);
extern void func_0203193c(void *);
extern int func_02006334(void *);
extern void Task_InvokeLockedIrq(void *);
extern int func_02001540(void);
extern void func_020057dc(void *);
extern void *func_0209bfc8(void);
extern void func_02007ff4(void);
extern int func_0208cc90(void);
extern void func_02085054(int *);
extern void func_02093820(void);
extern void *func_020085b4(void);
extern void func_02021018(void);
extern char data_021040ac[];
extern int data_0210249c;
extern int data_021a63d0[];
struct State { int f0; char pad[0x338]; int region; };
extern struct State data_02103da4;
extern int data_02186afc;
extern int data_02103da8;
void func_02006394(void) {
    MIi_CpuClear16(0, (int)data_021040ac, 0xe70);
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    func_0208c840();
    data_0210249c = 1;
    GX_Init();
    PXI_Init();
    RTC_Init();
    *(unsigned short *)0x04000304 &= ~0x8000;
    func_02005ee0();
    data_02103da4.f0 = data_021a63d0[1];
    func_020062cc();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    func_0200a994();
    func_02006950();
    func_02034a48();
    data_02186afc = 0;
    func_020318b8();
    func_0203192c(func_02006334);
    func_0203193c(Task_InvokeLockedIrq);
    func_020057dc(func_02001540);
    switch (((unsigned char *)func_0209bfc8())[0xf]) {
    case 'J': data_02103da4.region = 0; break;
    case 'E': data_02103da4.region = 1; break;
    case 'P': data_02103da4.region = 2; break;
    }
    func_02007ff4();
    *(unsigned short *)0x04000304 = (*(unsigned short *)0x04000304 & 0xfffffdf1) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cc90();
    func_02085054(&data_02103da8);
    GX_VBlankIntr(1);
    func_02093820();
    if (func_020085b4()) func_02021018();
}
