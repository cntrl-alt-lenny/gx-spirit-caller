#include "../game/file_system.h"

#include <nitro/mi.h>
#include <nitro/os_cache.h>

#include "game/overlay_digest.h"

typedef unsigned char u8;

/* With a file-scope declaration the compiler folds the difference of the two addresses. */
static inline const OverlayDigest *hashTable(void) {
    extern OverlayDigest gFsOverlayDigestBoundary[];

    return gFsOverlayDigestBoundary;
}

extern u32 FSi_GetOverlayBinarySize(u8 *overlay);
extern void OS_HaltForever(void);
extern void MIi_UncompressBackward(void *p);

typedef void (*Init)(void);

void FS_StartOverlay(FsOverlayInfo *p) {
    Init *cur;
    Init *end;
    u32 size = FSi_GetOverlayBinarySize((u8 *)p);

    if (*(unsigned short *)0x027ffc40 == 2) {
        int ok = 0;

        if (p->flags & 2) {
            extern OverlayDigest gFsOverlayDigestBoundary[];
            int span = (int)gFsOverlayDigestBoundary - (int)hashTable();

            if (p->id < span / (int)sizeof(OverlayDigest)) {
                ok = FSi_CompareDigest(hashTable()[p->id].digest, p->ramStart, size);
            }
        }
        if (!ok) {
            MI_CpuFill8(p->ramStart, 0, size);
            OS_HaltForever();
            return;
        }
    }
    if (p->flags & 1) {
        MIi_UncompressBackward(p->ramStart + size);
    }
    DC_FlushRange(p->ramStart, p->ramSize);
    cur = p->sinitStart;
    end = p->sinitEnd;
    for (; cur < end; cur++) {
        if (*cur) {
            (*cur)();
        }
    }
}
