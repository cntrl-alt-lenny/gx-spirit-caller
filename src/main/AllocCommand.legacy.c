#include <nitro/os_irq.h>

typedef struct list_node_4 {
    struct list_node_4 *next;
} list_node_4_t;

extern list_node_4_t *gSndFreeCommands;  /* head */
extern void          *gSndFreeCommandTail;  /* tail */

list_node_4_t *AllocCommand(void) {
    int saved;
    list_node_4_t *head;
    list_node_4_t *nxt;
    saved = OS_DisableIrq();
    head = gSndFreeCommands;
    if (head == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    nxt = head->next;
    gSndFreeCommands = nxt;
    if (nxt == 0) {
        gSndFreeCommandTail = 0;
    }
    OS_RestoreIrq(saved);
    return head;
}
