#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

extern void OS_Init(void);
extern void OS_InitAlarm(void);
extern void func_0208c758(void);
extern void GX_Init(void);
/* This caller supplies no argument although the C thunk takes a pointer. */
extern void func_02005ec4(void);
extern void func_020062b0(void);
extern void FS_Init(int);
extern unsigned int OS_GetArenaLo(unsigned int);
extern unsigned int OS_GetArenaHi(unsigned int);
extern void func_0200a978(void);
extern void func_02006934(void);
extern int func_020349f8(void);
extern void func_02031864(void);
extern void func_020318d8(void *);
extern void func_020318e8(void *);
extern int func_02006318(void *);
extern void Task_InvokeLockedIrq(void *);
extern int func_02001520(void);
extern void func_020057c0(void *);
extern void *func_0209bed4(void);
extern void func_02007fd8(void);
extern int func_0208cba8(void);
extern void func_02084f6c(int *);
extern void func_0209372c(void);
extern void *func_02008598(void);
extern void func_02020fc4(void);
extern char data_02103fcc[];
extern int data_021023bc;
extern int data_021a62f0[];
struct State { int f0; char pad[0x338]; int region; };
extern struct State data_02103cc4;
extern int data_02186a1c;
extern int data_02103cc8;
void func_02006378(void) {
    MIi_CpuClear16(0, (int)data_02103fcc, 0xe70);
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    func_0208c758();
    data_021023bc = 1;
    GX_Init();
    PXI_Init();
    RTC_Init();
    *(unsigned short *)0x04000304 &= ~0x8000;
    func_02005ec4();
    data_02103cc4.f0 = data_021a62f0[1];
    func_020062b0();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    func_0200a978();
    func_02006934();
    func_020349f8();
    data_02186a1c = 0;
    func_02031864();
    func_020318d8(func_02006318);
    func_020318e8(Task_InvokeLockedIrq);
    func_020057c0(func_02001520);
    switch (((unsigned char *)func_0209bed4())[0xf]) {
    case 'J': data_02103cc4.region = 0; break;
    case 'E': data_02103cc4.region = 1; break;
    case 'P': data_02103cc4.region = 2; break;
    }
    func_02007fd8();
    *(unsigned short *)0x04000304 = (*(unsigned short *)0x04000304 & 0xfffffdf1) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    func_02084f6c(&data_02103cc8);
    GX_VBlankIntr(1);
    func_0209372c();
    if (func_02008598()) func_02020fc4();
}
