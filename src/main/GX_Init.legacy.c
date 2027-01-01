#include "game/gx_banks.h"
#include "game/gx_dma.h"
#include "game/display_load.h"
#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/mi.h>
#include <nitro/os_lock.h>

extern void OS_HaltForever(void);

void GX_Init(void) {
    int result;

    REG_POWCNT1 |= 0x8000;
    REG_POWCNT1 = (REG_POWCNT1 & 0xfffffdf1) | 0x20e;
    REG_POWCNT1 |= 1;
    GX_InitGXState();
    while (gGxVramLockId == 0) {
        result = OS_GetLockID();
        if (result == -3) {
            OS_HaltForever();
        }
        gGxVramLockId = result;
    }
    REG_DISPSTAT = 0;
    REG_DISPCNT = 0;
    if (gGxDmaChannel != -1) {
        MI_DmaFill32(gGxDmaChannel, (void *)REG_ADDR_BG0CNT, 0, 0x60);
        REG_MASTER_BRIGHT = 0;
        MI_DmaFill32(gGxDmaChannel, (void *)REG_ADDR_DB_DISPCNT, 0, 0x70);
    } else {
        Fill32(0, (void *)REG_ADDR_BG0CNT, 0x60);
        REG_MASTER_BRIGHT = 0;
        Fill32(0, (void *)REG_ADDR_DB_DISPCNT, 0x70);
    }
    REG_BG2PA = 0x100;
    REG_BG2PD = 0x100;
    REG_BG3PA = 0x100;
    REG_BG3PD = 0x100;
    REG_DB_BG2PA = 0x100;
    REG_DB_BG2PD = 0x100;
    REG_DB_BG3PA = 0x100;
    REG_DB_BG3PD = 0x100;
}
