#include <nitro/os_irq.h>

typedef struct {
    int a, b;
    unsigned char *data;
    int active;
} Entry;
extern void OS_HaltForever(void);

void Mb_AddCacheRange(char *cache, int start, int size, unsigned char *data, int state) {
    int saved;
    Entry *entry;
    Entry *end;
    saved = OS_DisableIrq();
    entry = (Entry *)(cache + 0x30);
    end = (Entry *)(cache + 0x70);
    for (;;) {
        if (entry >= end) OS_HaltForever();
        if (entry->active == 0) {
            entry->a = start;
            entry->b = size;
            entry->data = data;
            entry->active = state;
            break;
        }
        entry++;
    }
    OS_RestoreIrq(saved);
}
