#include "../game/download_play.h"
#include <nitro/os_irq.h>

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int Mb_ReadCacheRange(char *ctx, int address, void *dst, unsigned int size) {
    int result = 0;
    int saved;
    MbCacheBlock *entry;
    MbCacheBlock *end;
    saved = OS_DisableIrq();
    entry = (MbCacheBlock *)(ctx + 0x30);
    end = (MbCacheBlock *)(ctx + 0x70);
    for (; entry < end; entry++) {
        if ((unsigned int)entry->state >= 2) {
            int offset = address - entry->start;
            if (offset >= 0 && offset + size <= entry->size) {
                MI_CpuCopyBytes(entry->data + offset, dst, size);
                *(int *)ctx = 0;
                result = 1;
                break;
            }
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
