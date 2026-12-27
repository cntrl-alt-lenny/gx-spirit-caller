#include <nitro/os_irq.h>

typedef struct list_node_3 {
    struct list_node_3 *next;
} list_node_3_t;

extern list_node_3_t *data_021a6754;  /* head */
extern list_node_3_t *data_021a6758;  /* tail */

void SND_PushCommand(list_node_3_t *command) {
    int saved = OS_DisableIrq();
    if (data_021a6758 == 0) {
        data_021a6758 = command;
        data_021a6754 = command;
    } else {
        data_021a6758->next = command;
        data_021a6758 = command;
    }
    command->next = 0;
    OS_RestoreIrq(saved);
}
