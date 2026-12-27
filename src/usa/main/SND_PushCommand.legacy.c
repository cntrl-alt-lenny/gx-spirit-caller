#include <nitro/os_irq.h>

typedef struct list_node_3 {
    struct list_node_3 *next;
} list_node_3_t;

extern list_node_3_t *data_021a6674;  /* head */
extern list_node_3_t *data_021a6678;  /* tail */

void SND_PushCommand(list_node_3_t *command) {
    int saved = OS_DisableIrq();
    if (data_021a6678 == 0) {
        data_021a6678 = command;
        data_021a6674 = command;
    } else {
        data_021a6678->next = command;
        data_021a6678 = command;
    }
    command->next = 0;
    OS_RestoreIrq(saved);
}
