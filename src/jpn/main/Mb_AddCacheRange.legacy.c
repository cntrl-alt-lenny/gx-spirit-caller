#include "../game/download_play.h"
#include <nitro/os_irq.h>

extern void OS_HaltForever(void);

void Mb_AddCacheRange(char *cache, int start, int size, unsigned char *data, int state) {
    int saved;
    MbCacheBlock *entry;
    MbCacheBlock *end;
    saved = OS_DisableIrq();
    entry = (MbCacheBlock *)(cache + 0x30);
    end = (MbCacheBlock *)(cache + 0x70);
    for (;;) {
        if (entry >= end) {
            OS_HaltForever();
        }
        if (entry->state == 0) {
            entry->start = start;
            entry->size = size;
            entry->data = data;
            entry->state = state;
            break;
        }
        entry++;
    }
    OS_RestoreIrq(saved);
}
