#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

#include "game/main_loop.h"

extern void OS_Init(void);
extern void OS_InitAlarm(void);
extern void func_0208c840(void);
extern void GX_Init(void);
extern void VBlank_StartInterrupt(void);
extern void FS_Init(int);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void Sound_Start(void);
extern void Memory_Init(void);
extern int func_02034a48(void);
extern void func_020318b8(void);
extern void func_0203192c(void *fn);
extern void func_0203193c(void *fn);
extern void *Memory_AllocIrqOff(int size);
extern void Task_InvokeLockedIrq(void *block);
extern void *func_0209bfc8(void);
extern void Save_Init(void);
extern void func_02085054(int *);
extern int Save_WasDamaged(void);
extern int ErrorScreen_ShowDamagedSave(void);
extern int gGxDmaChannel;
extern struct {
    int unk00;
    void *thread;
} gOsThreadInfo;
extern int data_02186afc;
extern int data_02103da8;

void Main_Init(void) {
    MIi_CpuClear16(0, &gSharedState, sizeof(gSharedState));
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    func_0208c840();
    gGxDmaChannel = 1;
    GX_Init();
    PXI_Init();
    RTC_Init();
    REG_POWCNT1 &= ~LCD_SWAP;
    Touch_Init();
    data_02103da4->thread = gOsThreadInfo.thread;
    VBlank_StartInterrupt();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    Sound_Start();
    Memory_Init();
    func_02034a48();
    data_02186afc = 0;
    func_020318b8();
    func_0203192c(Memory_AllocIrqOff);
    func_0203193c(Task_InvokeLockedIrq);
    Scene_SetFunction(Scene_Run);
    switch (((unsigned char *)func_0209bfc8())[0xf]) {
    case 'J': data_02103da4->shared.version = 0; break;
    case 'E': data_02103da4->shared.version = 1; break;
    case 'P': data_02103da4->shared.version = 2; break;
    }
    Save_Init();
    REG_POWCNT1 = (REG_POWCNT1 & 0xfffffdf1) | 0x20e;
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cc90();
    func_02085054(&data_02103da8);
    GX_VBlankIntr(1);
    func_02093820();
    if (Save_WasDamaged()) {
        ErrorScreen_ShowDamagedSave();
    }
}
