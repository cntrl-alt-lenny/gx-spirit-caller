#include <nitro/os_irq.h>

typedef struct node {
    char _pad_00[0x70];
    short m70; /* +0x70 ldrsh */
    char _pad_72[0x7c - 0x72];
    struct node *m7c; /* +0x7c next */
} node_t;

extern int SOCL_Close(node_t *self);
extern node_t *gSoclStartupSocket; /* active head */
extern node_t *gSoclSocketList; /* list head   */
extern int gSoclTrashSockets;

int SOCL_CloseAll(void) {
    node_t *cur;
    int saved;

    for (;;) {
        saved = OS_DisableIrq();
        cur = gSoclSocketList;
        if (cur != 0) {
            node_t *n = gSoclStartupSocket;

            do {
                if (cur != n && !(cur->m70 & 0x10)) {
                    break;
                }
                cur = cur->m7c;
            } while (cur != 0);
        }
        OS_RestoreIrq(saved);
        if (cur == 0) {
            break;
        }
        SOCL_Close(cur);
    }
    if (gSoclSocketList != 0) {
        if (gSoclSocketList != gSoclStartupSocket) {
            goto ret_bad;
        }
        if (gSoclSocketList->m7c != 0) {
            goto ret_bad;
        }
    }
    if (gSoclTrashSockets == 0) {
        return 0;
    }
ret_bad:
    return ~0x19;
}
