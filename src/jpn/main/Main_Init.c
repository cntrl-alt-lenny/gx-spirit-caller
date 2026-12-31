#include "../game/gx_dma.h"
#include "../game/main_core.h"
#include "../game/geometry_state.h"
#include "../game/alarm_ops.h"
#include "../game/cartridge_slot.h"
#include "../game/display_load.h"
#include "../game/model_resources.h"
#include "../game/save_io.h"
#include "../game/sound_playback.h"
#include "../game/system_start.h"
#include "../game/wifi_link.h"
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <nitro/rtc.h>
#include <nitro/pxi.h>

/* Cartridge_GetHeaderCopy  the cartridge header */

#include "../game/main_loop.h"

/* SharedState.version, by the last letter of the game code. */
enum { GAME_JAPANESE, GAME_USA, GAME_EUROPEAN };
#define HEADER_REGION 0xf               /* offset of that letter in the cartridge header */
#define POWER_GRAPHICS 0x20e            /* of POWCNT1: both 2D engines and the 3D engine */

extern void func_0208c758(void);
extern void FS_Init(u32 dmaChannel);
extern void Memory_Init(void);
extern void *Memory_AllocIrqOff(int size);
extern void Memory_FreeBlockIrqOff(void *block);
extern int ErrorScreen_ShowDamagedSave(void);
/* The thread header defines u32 as long, incompatible with the game headers here. */
extern struct {
    unsigned short switchPending, switchBlocked;
    void *current;
} gOsThreadInfo;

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
    gMainThread->thread = gOsThreadInfo.current;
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
