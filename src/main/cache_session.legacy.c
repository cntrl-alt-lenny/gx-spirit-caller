/* cache_session: store (g, key, port) in the 4-entry cache: reuse the entry
 * matching (key, port), else the first free one, else the oldest. */
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef struct {
    unsigned char name[0x20];
    unsigned char data[0x30];
    unsigned int stamp;
    unsigned int key;
    unsigned short port;
    unsigned char used;
    unsigned char _pad;
} Entry;

extern Entry gSslSessionCache[4];
extern void func_02094688(void *src, void *dst, int n);

void cache_session(void *g, unsigned int key, unsigned int port) {
    Entry *best;
    int irq;
    unsigned int now;
    int i;
    unsigned int best_age;
    Entry *e;

    irq = OS_DisableIrq();
    now = (unsigned int)(OS_GetTick() >> 16);
    best = gSslSessionCache;
    best_age = 0;
    i = 0;
    e = gSslSessionCache;
    for (; i < 4; i++, e++) {
        if (e->used != 0 && key != 0 && key == e->key && port != 0 && port == e->port) {
            best = e;
            break;
        }
        if (best_age != 0xffffffff) {
            if (e->used == 0) {
                best_age = 0xffffffff;
                best = e;
            } else {
                unsigned int age = now - e->stamp;

                if (age > best_age) {
                    best_age = age;
                    best = e;
                }
            }
        }
    }
    func_02094688((char *)g + 0x74, best, 0x20);
    func_02094688(g, best->data, 0x30);
    best->stamp = now;
    best->used = 1;
    best->key = key;
    best->port = port;
    OS_RestoreIrq(irq);
}
