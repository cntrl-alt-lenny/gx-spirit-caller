#include <nitro/os_irq.h>

typedef struct Node {
    int key;
    struct Node *next;
} Node;

extern int FSi_GetPackedName(int, int);
extern Node *data_021a8228;

Node *FS_FindArchive(int name, int length) {
    int key = FSi_GetPackedName(name, length);
    int irqState = OS_DisableIrq();
    Node *node = data_021a8228;
    while (node != 0 && node->key != key) {
        node = node->next;
    }
    OS_RestoreIrq(irqState);
    return node;
}
