#include <nitro/os_irq.h>

typedef struct {
    int start;
    unsigned int size;
    unsigned char *data;
    unsigned int active;
} Entry;
extern void func_02094688(const void *src, void *dst, unsigned int size);

int Mb_ReadCacheRange(char *ctx, int address, void *dst, unsigned int size) {
    int result = 0;
    int saved;
    Entry *entry;
    Entry *end;
    saved = OS_DisableIrq();
    entry = (Entry *)(ctx + 0x30);
    end = (Entry *)(ctx + 0x70);
    for (; entry < end; entry++) {
        if (entry->active >= 2) {
            int offset = address - entry->start;
            if (offset >= 0 && offset + size <= entry->size) {
                func_02094688(entry->data + offset, dst, size);
                *(int *)ctx = 0;
                result = 1;
                break;
            }
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
