/* Load the program again from the card before a restart: its header (when it does not start at
 * the front of the card), then the ARM9 and ARM7 programs the header describes. */
#include "../../game/cartridge_slot.h"
#include "../../game/system_start.h"
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

typedef unsigned int u32;

extern void DC_StoreAll(void);
extern void DC_InvalidateAll(void);
extern void IC_InvalidateAll(void);

void OSi_ReloadRomData(void) {
    u32 base = *(u32 *)0x027ffc2c;

    if (base >= 0x8000) {
        OSi_ReadCardRom32(base, (void *)0x027ffe00, 0x160);
    }
    {
        u32 arm9Src = *(u32 *)0x027ffe20;
        u32 arm9Dest = *(u32 *)0x027ffe28;
        u32 arm9Size = *(u32 *)0x027ffe2c;
        u32 arm7Src = *(u32 *)0x027ffe30;
        u32 arm7Dest = *(u32 *)0x027ffe38;
        u32 arm7Size = *(u32 *)0x027ffe3c;
        int mask = OS_DisableIrq();

        DC_StoreAll();
        DC_InvalidateAll();
        OS_RestoreIrq(mask);
        IC_InvalidateAll();
        DC_WaitWriteBufferEmpty();
        arm9Src += base;
        arm7Src += base;
        if (arm9Src < 0x8000) {
            u32 skipped = 0x8000 - arm9Src;
            arm9Dest += skipped;
            arm9Size -= skipped;
            arm9Src = 0x8000;
        }
        OSi_ReadCardRom32(arm9Src, (void *)arm9Dest, arm9Size);
        OSi_ReadCardRom32(arm7Src, (void *)arm7Dest, arm7Size);
    }
}
