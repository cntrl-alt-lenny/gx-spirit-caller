#include <nitro/os_irq.h>

typedef struct list_node_3 {
    struct list_node_3 *next;
} list_node_3_t;

extern list_node_3_t *gSndPendingCommandHead;  /* head */
extern list_node_3_t *gSndCommandListTail;  /* tail */

void SND_PushCommand(list_node_3_t *command) {
    int saved = OS_DisableIrq();
    if (gSndCommandListTail == 0) {
        gSndCommandListTail = command;
        gSndPendingCommandHead = command;
    } else {
        gSndCommandListTail->next = command;
        gSndCommandListTail = command;
    }
    command->next = 0;
    OS_RestoreIrq(saved);
}
