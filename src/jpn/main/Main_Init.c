#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

extern void OS_Init(void);
extern void OS_InitAlarm(void);
extern void func_0208c758(void);
extern void GX_Init(void);
extern void Touch_Init(void);
extern void VBlank_StartInterrupt(void);
extern void FS_Init(int);
extern unsigned int OS_GetArenaLo(unsigned int);
extern unsigned int OS_GetArenaHi(unsigned int);
extern void Sound_Start(void);
extern void Memory_Init(void);
extern int func_020349f8(void);
extern void func_02031864(void);
extern void func_020318d8(void *);
extern void func_020318e8(void *);
extern int Memory_AllocIrqOff(void *);
extern void Task_InvokeLockedIrq(void *);
extern int Scene_Run(void);
extern void Scene_SetFunction(void *);
extern void *func_0209bed4(void);
extern void Save_Init(void);
extern int func_0208cba8(void);
extern void func_02084f6c(int *);
extern void func_0209372c(void);
extern void *Save_WasDamaged(void);
extern int ErrorScreen_ShowDamagedSave(void);
extern char gSharedState[];
extern int gGxDmaChannel;
extern int gOsThreadInfo[];
struct State { int f0; char pad[0x338]; int region; };
extern struct State data_02103cc4;
extern int data_02186a1c;
extern int data_02103cc8;
void Main_Init(void) {
    MIi_CpuClear16(0, (int)gSharedState, 0xe70);
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    func_0208c758();
    gGxDmaChannel = 1;
    GX_Init();
    PXI_Init();
    RTC_Init();
    *(unsigned short *)0x04000304 &= ~0x8000;
    Touch_Init();
    data_02103cc4.f0 = gOsThreadInfo[1];
    VBlank_StartInterrupt();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    Sound_Start();
    Memory_Init();
    func_020349f8();
    data_02186a1c = 0;
    func_02031864();
    func_020318d8(Memory_AllocIrqOff);
    func_020318e8(Task_InvokeLockedIrq);
    Scene_SetFunction(Scene_Run);
    switch (((unsigned char *)func_0209bed4())[0xf]) {
    case 'J': data_02103cc4.region = 0; break;
    case 'E': data_02103cc4.region = 1; break;
    case 'P': data_02103cc4.region = 2; break;
    }
    Save_Init();
    *(unsigned short *)0x04000304 = (*(unsigned short *)0x04000304 & 0xfffffdf1) | 0x20e;
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    func_02084f6c(&data_02103cc8);
    GX_VBlankIntr(1);
    func_0209372c();
    if (Save_WasDamaged()) ErrorScreen_ShowDamagedSave();
}
