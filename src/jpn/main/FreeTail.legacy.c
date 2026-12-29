#include "../game/heap_ops.h"

typedef struct FrameHeapState {
    char pad[8];
    void *tailAlloc;
    struct FrameHeapState *next;
} FrameHeapState;

#include "../game/library_objects.h"

void FreeTail(FndHeapHead *heap) {
    FrameHeapState *node;
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);
    node = body->states;
    while (node != 0) {
        node->tailAlloc = heap->end;
        node = node->next;
    }
    body->tailAlloc = heap->end;
}
