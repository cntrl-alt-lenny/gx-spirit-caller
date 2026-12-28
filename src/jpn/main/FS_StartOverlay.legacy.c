#include "../game/file_system.h"

#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef unsigned char u8;
typedef struct {
    u32 digest[5];
} Entry;

static inline const Entry *hashTable(void) {
    extern Entry gFsOverlayDigestBoundary[];

    return gFsOverlayDigestBoundary;
}

extern u32 FSi_GetOverlayBinarySize(u8 *overlay);
extern int FSi_CompareDigest(const unsigned long *expected, const unsigned char *data, int size);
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
            extern Entry gFsOverlayDigestBoundary[];
            int span = (int)gFsOverlayDigestBoundary - (int)hashTable();

            if (p->id < span / (int)sizeof(Entry)) {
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
