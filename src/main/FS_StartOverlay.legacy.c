#include "game/file_system.h"
#include "game/shared_work.h"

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

/* Makes a loaded overlay ready: unpacks it and runs its constructors. If the program came without a
 * card, the overlay must first match its digest; one without a digest, or with another one, is
 * wiped and the program stops for good. */
void FS_StartOverlay(FsOverlayInfo *overlay) {
    Init *cur;
    Init *end;
    u32 size = FSi_GetOverlayBinarySize((u8 *)overlay);

    if (BOOT_SOURCE == BOOT_WITHOUT_CARD) {
        int ok = 0;

        if (overlay->flags & FS_OVERLAY_HAS_DIGEST) {
            extern OverlayDigest gFsOverlayDigestBoundary[];
            int span = (int)gFsOverlayDigestBoundary - (int)hashTable();

            if (overlay->id < span / (int)sizeof(OverlayDigest)) {
                ok = FSi_CompareDigest(hashTable()[overlay->id].digest, overlay->ramStart, size);
            }
        }
        if (!ok) {
            MI_CpuFill8(overlay->ramStart, 0, size);
            OS_HaltForever();
            return;
        }
    }
    if (overlay->flags & FS_OVERLAY_PACKED) {
        MIi_UncompressBackward(overlay->ramStart + size);
    }
    DC_FlushRange(overlay->ramStart, overlay->ramSize);
    cur = overlay->sinitStart;
    end = overlay->sinitEnd;
    for (; cur < end; cur++) {
        if (*cur) {
            (*cur)();
        }
    }
}
