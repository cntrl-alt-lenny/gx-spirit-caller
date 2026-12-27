#include <nnsys/fnd.h>

typedef unsigned char u8;
struct List {
    int head;
    int tail;
};
struct Node {
    int pad0;
    struct List *list;
    char pad8[0x35];
    u8 prio;
};
extern void NNS_FndInsertListObject(struct List *list, struct Node *before, struct Node *object);

void InsertPlayerList(struct List *l, struct Node *n) {
    struct Node *p = NNS_FndGetNextListObject(l, 0);

    if (p != 0) {
        do {
            if (n->prio < p->prio) {
                break;
            }
            p = NNS_FndGetNextListObject(l, p);
        } while (p != 0);
    }
    NNS_FndInsertListObject(l, p, n);
    n->list = l;
}
