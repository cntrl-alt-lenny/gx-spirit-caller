/* find_session_from_id: look up the cache entry (used, no key, no port) whose name
 * equals g's name at 0x74 and copy its data into g; f30 reports a hit. */
#include <nitro/os_irq.h>
#include <runtime/string.h>

typedef struct {
    unsigned char name[0x20];
    unsigned char data[0x30];
    unsigned int stamp;
    unsigned int key;
    unsigned short port;
    unsigned char used;
    unsigned char _pad;
} Entry;
typedef struct {
    unsigned char _pad_00[0x30];
    unsigned char f30;
} Ctx;
extern Entry data_021a063c[4];
extern void func_02094688(void *src, void *dst, int n);

void find_session_from_id(Ctx *g) {
    int i;
    int irq;
    Entry *e;

    irq = OS_DisableIrq();
    i = 0;
    e = data_021a063c;
    g->f30 = 0;
    for (; i < 4; i++, e++) {
        if (e->used != 0 && e->key == 0 && e->port == 0 &&
            memcmp(e, (char *)g + 0x74, 0x20) == 0) {
            func_02094688(e->data, g, 0x30);
            g->f30 = 1;
            break;
        }
    }
    OS_RestoreIrq(irq);
}
