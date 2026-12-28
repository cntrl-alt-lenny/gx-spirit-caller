/* Snd_CountUnsentCommands: IRQ-bracketed linked-list traversal counter.
 * Counts the number of `next` pointer hops from `gSndPendingCommandHead`
 * to a NULL terminator. Returns 0 if the head pointer is NULL.
 *
 * Style A epilogue → routed via .legacy.c (mwcc 1.2/sp2p3).
 */

#include <nitro/os_irq.h>

typedef struct list_node {
    struct list_node *next;
} list_node_t;

extern list_node_t *gSndPendingCommandHead;

int Snd_CountUnsentCommands(void) {
    int saved = OS_DisableIrq();
    int count = 0;
    list_node_t *p = gSndPendingCommandHead;
    while (p != 0) {
        p = p->next;
        count++;
    }
    OS_RestoreIrq(saved);
    return count;
}
