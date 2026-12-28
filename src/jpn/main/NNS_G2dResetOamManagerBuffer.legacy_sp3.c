#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    int engine;
    u16 firstSprite, lastSprite, nextSprite, firstMatrix, lastMatrix, nextMatrix;
    u16 managerId;
    u16 pad12;
    int copyWholeRange;
} OamManager;

typedef unsigned char Bank[0x540];
extern Bank gNNS_G2dOamManagerBuffers[];
extern int gGxDmaChannel;
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

/* Fill the valid range in whole-range mode or just the first halfword of each sprite otherwise.
 * Rewind both allocation cursors in either mode. */
void NNS_G2dResetOamManagerBuffer(OamManager *manager) {
    if (manager->copyWholeRange) {
        u32 size;
        u32 ptr;
        int valid = 0;

        if (manager->nextSprite <= manager->lastSprite + 1) {
            if (manager->firstSprite <= (u32)manager->lastSprite) {
                valid = 1;
            }
        }
        if (!valid) {
            size = 0;
        } else {
            size = (u16)(manager->lastSprite - manager->firstSprite + 1) * 8;
        }
        ptr = manager->engine;
        ptr *= sizeof(Bank);
        ptr += (u32)gNNS_G2dOamManagerBuffers;
        ptr += 0x100;
        ptr += manager->firstSprite * 8;
        DC_InvalidateRange((void *)ptr, size);
        if (gGxDmaChannel != -1) {
            MI_DmaFill32(gGxDmaChannel, (void *)ptr, 0xc0, size);
        } else {
            Fill32(0xc0, (void *)ptr, size);
        }
    } else {
        u32 base = manager->engine;
        u16 *ptr;

        base *= sizeof(Bank);
        base += (u32)gNNS_G2dOamManagerBuffers;
        base += 0x100;
        ptr = (u16 *)(base + manager->firstSprite * 8);
        u16 count = manager->lastSprite - manager->firstSprite + 1;
        u16 i;

        for (i = 0; i < count; i++) {
            *ptr = 0xc0;
            ptr += 4;
        }
    }
    manager->nextSprite = manager->firstSprite;
    manager->nextMatrix = manager->firstMatrix;
}
