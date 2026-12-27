#include <nitro/os_irq.h>
#include <nnsys/fnd.h>

extern void FreeCommandBuffer(void *buffer);

typedef struct {
    char _pad[8];
    int  f_8;
} Node0208a6b8;

void RemoveCommandByPlayer(void *list, int target) {
    Node0208a6b8 *next;
    Node0208a6b8 *node;
    int irq;

    irq = OS_DisableIrq();

    node = NNS_FndGetNextListObject(list, 0);
    while (node != 0) {
        next = NNS_FndGetNextListObject(list, node);
        if (node->f_8 == target) {
            NNS_FndRemoveListObject(list, node);
            FreeCommandBuffer(node);
        }
        node = next;
    }

    OS_RestoreIrq(irq);
}
