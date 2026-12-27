#include <nnsys/fnd.h>

typedef struct {
    void *head, *tail;
    unsigned short count, offset;
} List;
struct Pool {
    void *heap;
    char list[0x10];
};

typedef struct Node {
    void *prev, *next;
    int size;
    void (*callback)(void *, int, int, int);
    int arg2, arg3;
    int pad[2];
    char data[1];
} Node;

extern void *NNS_FndGetPrevListObject(void *list, void *object);
extern void NNS_FndFreeToFrmHeap(void *p, int flags);
extern void EraseSync(void);
extern int NewSection(struct Pool *p);

void NNS_SndHeapClear(struct Pool *p) {
    void *group;
    Node *node;
    int called = 0;

    group = NNS_FndGetPrevListObject(p->list, 0);
    while (group) {
        node = NNS_FndGetPrevListObject(group, 0);
        while (node) {
            if (node->callback) {
                node->callback(node->data, node->size, node->arg2, node->arg3);
                called = 1;
            }
            node = NNS_FndGetPrevListObject(group, node);
        }
        NNS_FndRemoveListObject((List *)p->list, group);
        group = NNS_FndGetPrevListObject(p->list, 0);
    }
    NNS_FndFreeToFrmHeap(p->heap, 3);
    if (called) {
        EraseSync();
    }
    NewSection(p);
}
