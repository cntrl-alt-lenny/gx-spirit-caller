#include "../game/gx_dma.h"
#include "../game/display_load.h"
#include <nitro/mi.h>

#define OAM_DB 0x07000400 /* the sub engine's sprites */

/* `offset` counts bytes from the start of the sprite memory. */
void GXS_LoadOAM(const void *src, unsigned int offset, unsigned int size) {
    int channel = gGxDmaChannel;

    if (channel != -1 && size > 0x30) {
        MI_DmaCopy32(channel, src, (void *)(offset + OAM_DB), size);
    } else {
        Copy32(src, (void *)(offset + OAM_DB), size);
    }
}
