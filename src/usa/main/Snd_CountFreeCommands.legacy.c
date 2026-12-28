/* Snd_CountFreeCommands: identical shape to Snd_CountUnsentCommands — IRQ-bracketed
 * linked-list traversal counter, different head pointer.
 */

#include <nitro/os_irq.h>

typedef struct list_node_2 {
    struct list_node_2 *next;
} list_node_2_t;

extern list_node_2_t *gSndFreeCommands;

int Snd_CountFreeCommands(void) {
    int saved = OS_DisableIrq();
    int count = 0;
    list_node_2_t *p = gSndFreeCommands;
    while (p != 0) {
        p = p->next;
        count++;
    }
    OS_RestoreIrq(saved);
    return count;
}
