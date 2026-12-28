#include <nitro/os_irq.h>
#include <runtime/string.h>

typedef struct {
    char pad[0x54];
    int f54;
    unsigned short f58;
    unsigned char f5a;
    char pad5b;
} Entry02077d08;

extern Entry02077d08 gSslSessionCache[4];

void purge_session(void *packet) {
    int i;
    int state;
    Entry02077d08 *entry;

    state = OS_DisableIrq();
    entry = gSslSessionCache;
    for (i = 0; i < 4; i++, entry++) {
        if (entry->f5a && memcmp((unsigned char *)entry, (unsigned char *)packet + 0x74, 32) == 0) {
            entry->f5a = 0;
            break;
        }
    }
    OS_RestoreIrq(state);
}
