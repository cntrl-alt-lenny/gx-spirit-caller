#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

#include "../game/main_loop.h"

/* SharedState.version, by the last letter of the game code. */
enum { GAME_JAPANESE, GAME_USA, GAME_EUROPEAN };
#define HEADER_REGION 0xf               /* offset of that letter in the cartridge header */
#define POWER_GRAPHICS 0x20e            /* of POWCNT1: both 2D engines and the 3D engine */

extern void OS_Init(void);
extern void OS_InitAlarm(void);
extern void func_0208c758(void);
extern void GX_Init(void);
extern void VBlank_StartInterrupt(void);
extern void FS_Init(u32 dmaChannel);
extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void Sound_Start(void);
extern void Memory_Init(void);
extern int Wifi_InitSavedSettingsWithCallbacks(void);
extern void Task_InitQueues(void);
extern void Task_SetAllocator(void *(*fn)(int arg));
extern void Task_SetRemovalCallback(void (*fn)(void *node));
extern void *Memory_AllocIrqOff(int size);
extern void Memory_FreeBlockIrqOff(void *block);
extern void *Cartridge_GetHeaderCopy(void);       /* the cartridge header */
extern void Save_Init(void);
extern void G3d_InstallCommandBuffer(int *p);
extern int Save_WasDamaged(void);
extern int ErrorScreen_ShowDamagedSave(void);
extern int gGxDmaChannel;
extern struct {
    int unk00;
    void *thread;
} gOsThreadInfo;
extern int data_02186a1c;
extern int gG3dCommandBuffer;               /* the command buffer of the 3D library */

/* Starts the hardware, the libraries and the game's own parts, up to the first scene. */
void Main_Init(void) {
    MIi_CpuClear16(0, &gSharedState, sizeof(gSharedState));
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    func_0208c758();
    gGxDmaChannel = 1;
    GX_Init();
    PXI_Init();
    RTC_Init();
    REG_POWCNT1 &= ~LCD_SWAP;
    Touch_Init();
    gMainThread->thread = gOsThreadInfo.thread;
    VBlank_StartInterrupt();
    FS_Init(2);
    OS_GetArenaLo(4);
    OS_GetArenaHi(4);
    Sound_Start();
    Memory_Init();
    Wifi_InitSavedSettingsWithCallbacks();
    data_02186a1c = 0;
    Task_InitQueues();
    Task_SetAllocator(Memory_AllocIrqOff);
    Task_SetRemovalCallback(Memory_FreeBlockIrqOff);
    Scene_SetFunction(Scene_Run);
    switch (((unsigned char *)Cartridge_GetHeaderCopy())[HEADER_REGION]) {
    case 'J': gMainThread->shared.version = GAME_JAPANESE; break;
    case 'E': gMainThread->shared.version = GAME_USA; break;
    case 'P': gMainThread->shared.version = GAME_EUROPEAN; break;
    }
    Save_Init();
    REG_POWCNT1 = (REG_POWCNT1 & ~POWER_GRAPHICS) | POWER_GRAPHICS;
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    G3d_InstallCommandBuffer(&gG3dCommandBuffer);
    GX_VBlankIntr(1);
    Os_WaitForVBlank();
    if (Save_WasDamaged()) {
        ErrorScreen_ShowDamagedSave();
    }
}
