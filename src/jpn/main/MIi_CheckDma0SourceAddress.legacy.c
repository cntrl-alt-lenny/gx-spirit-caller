#include <nitro/types.h>

/* What the source address does during a copy, as in the DMA control word. */
#define SOURCE_UP 0
#define SOURCE_DOWN 0x00800000

/* The top byte of an address says which memory it is in. */
#define REGION(address) ((address) & 0xff000000)
#define REGION_IO 0x04000000
#define REGION_CARTRIDGE 0x08000000

extern void OS_HaltForever(void); /* stops for good */

/* Its own file per region, because the function it calls is known by its address only.
 * Stops the game if DMA channel 0 is asked to read from the registers or from the cartridge slot
 * (or anything above it), at the start or at the end of the copy. */
void MIi_CheckDma0SourceAddress(u32 channel, u32 source, u32 size, u32 direction) {
    u32 region;

    if (channel != 0) {
        return;
    }

    region = REGION(source);
    switch (direction) {
    case SOURCE_DOWN:
        source -= size;
        break;
    case SOURCE_UP:
        source += size;
        break;
    }

    if (region == REGION_IO || region >= REGION_CARTRIDGE || REGION(source) == REGION_IO ||
        REGION(source) >= REGION_CARTRIDGE) {
        OS_HaltForever();
    }
}
