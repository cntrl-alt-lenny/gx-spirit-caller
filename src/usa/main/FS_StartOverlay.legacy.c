#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u32 digest[5];
} Entry;

static inline const Entry *hashTable(void) {
    extern Entry gFsOverlayDigestBoundary[];

    return gFsOverlayDigestBoundary;
}

extern u32 FSi_GetOverlayBinarySize(u8 *overlay);
extern int FSi_CompareDigest(unsigned int expected, int data, int size);
extern void OS_HaltForever(void);
extern void MIi_UncompressBackward(void *p);

typedef void (*Init)(void);
typedef struct {
    u32 id;
    u8 *start;
    u32 size;
    u32 extra;
    Init *first;
    Init *last;
    u32 file;
    u32 packedSize : 24;
    u32 flags : 8;
} Overlay;

void FS_StartOverlay(Overlay *p) {
    Init *cur;
    Init *end;
    u32 size = FSi_GetOverlayBinarySize((u8 *)p);

    if (*(unsigned short *)0x027ffc40 == 2) {
        int ok = 0;

        if (p->flags & 2) {
            extern Entry gFsOverlayDigestBoundary[];
            int span = (int)gFsOverlayDigestBoundary - (int)hashTable();

            if (p->id < span / (int)sizeof(Entry)) {
                ok = FSi_CompareDigest((u32)hashTable()[p->id].digest, (int)p->start, size);
            }
        }
        if (!ok) {
            MI_CpuFill8(p->start, 0, size);
            OS_HaltForever();
            return;
        }
    }
    if (p->flags & 1) {
        MIi_UncompressBackward(p->start + size);
    }
    DC_FlushRange(p->start, p->size);
    cur = p->first;
    end = p->last;
    for (; cur < end; cur++) {
        if (*cur) {
            (*cur)();
        }
    }
}
