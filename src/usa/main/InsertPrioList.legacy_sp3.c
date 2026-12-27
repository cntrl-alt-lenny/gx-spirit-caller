#include <nnsys/fnd.h>

typedef unsigned char u8;
struct List {
    int head;
    int tail;
};
struct Node {
    char pad[0x3d];
    u8 prio;
};
extern struct List data_021a4788;
extern void NNS_FndInsertListObject(struct List *list, struct Node *before, struct Node *object);

void InsertPrioList(struct Node *n) {
    struct Node *p = NNS_FndGetNextListObject(&data_021a4788, 0);

    if (p != 0) {
        do {
            if (n->prio < p->prio) {
                break;
            }
            p = NNS_FndGetNextListObject(&data_021a4788, p);
        } while (p != 0);
    }
    NNS_FndInsertListObject(&data_021a4788, p, n);
}
