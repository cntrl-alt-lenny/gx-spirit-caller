#include "../game/heap_ops.h"

typedef struct Node {
    char pad[8];
    void *value;
    struct Node *next;
} Node;

#include "../game/library_objects.h"

void FreeTail(FndHeapHead *heap) {
    Node *node;
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);
    node = body->states;
    while (node != 0) {
        node->value = heap->end;
        node = node->next;
    }
    body->tailAlloc = heap->end;
}
