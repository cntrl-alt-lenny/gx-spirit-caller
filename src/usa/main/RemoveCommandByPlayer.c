#include <nitro/os_irq.h>
#include <nnsys/fnd.h>

struct StreamCommand;
extern void FreeCommandBuffer(struct StreamCommand *buffer);

typedef struct StreamCommand {
    char _pad[8];
    struct SndArcStrmPlayer *player;
} StreamCommand;

void RemoveCommandByPlayer(void *list, struct SndArcStrmPlayer *target) {
    StreamCommand *next;
    StreamCommand *node;
    int irq;

    irq = OS_DisableIrq();

    node = NNS_FndGetNextListObject(list, 0);
    while (node != 0) {
        next = NNS_FndGetNextListObject(list, node);
        if (node->player == target) {
            NNS_FndRemoveListObject(list, node);
            FreeCommandBuffer(node);
        }
        node = next;
    }

    OS_RestoreIrq(irq);
}
