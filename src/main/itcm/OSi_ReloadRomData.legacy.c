/* Load the program again from the card before a restart: its header (when it does not start at
 * the front of the card), then the ARM9 and ARM7 programs the header describes. */
#include "game/cartridge_slot.h"
#include "game/rom_header.h"
#include "game/system_start.h"
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

typedef unsigned int u32;

/* Where the program starts on the card; the offsets in its header count from there. */
#define ROM_BASE (*(u32 *)0x027ffc2c)

#define SECURE_AREA_END 0x8000 /* what lies before it cannot be read in this way */

extern void DC_StoreAll(void);
extern void DC_InvalidateAll(void);
extern void IC_InvalidateAll(void);

void OSi_ReloadRomData(void) {
    u32 base = ROM_BASE;

    if (base >= SECURE_AREA_END) {
        OSi_ReadCardRom32(base, RUNNING_ROM_HEADER, ROM_HEADER_SIZE);
    }
    {
        u32 arm9Src = RUNNING_ROM_HEADER->arm9.offset;
        u32 arm9Dest = RUNNING_ROM_HEADER->arm9.address;
        u32 arm9Size = RUNNING_ROM_HEADER->arm9.size;
        u32 arm7Src = RUNNING_ROM_HEADER->arm7.offset;
        u32 arm7Dest = RUNNING_ROM_HEADER->arm7.address;
        u32 arm7Size = RUNNING_ROM_HEADER->arm7.size;
        int mask = OS_DisableIrq();

        DC_StoreAll();
        DC_InvalidateAll();
        OS_RestoreIrq(mask);
        IC_InvalidateAll();
        DC_WaitWriteBufferEmpty();
        arm9Src += base;
        arm7Src += base;
        if (arm9Src < SECURE_AREA_END) {
            u32 skipped = SECURE_AREA_END - arm9Src;
            arm9Dest += skipped;
            arm9Size -= skipped;
            arm9Src = SECURE_AREA_END;
        }
        OSi_ReadCardRom32(arm9Src, (void *)arm9Dest, arm9Size);
        OSi_ReadCardRom32(arm7Src, (void *)arm7Dest, arm7Size);
    }
}
