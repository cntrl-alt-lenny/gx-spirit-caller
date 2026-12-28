#include <nnsys/fnd.h>

#include "../game/library_objects.h"

FndHeapHead *FindContainHeap(FndList *node, void *key) {
    void *k;
    FndList *root;
    FndHeapHead *c;

    k = key;
    root = node;
    c = NNS_FndGetNextListObject(node, 0);
    while (c != 0) {
        if ((unsigned int)c->start <= (unsigned int)k && (unsigned int)k < (unsigned int)c->end) {
            FndHeapHead *r = FindContainHeap((FndList *)((char *)c + 0xc), k);

            if (r == 0) {
                r = c;
            }
            return r;
        }
        c = NNS_FndGetNextListObject(root, c);
    }
    return 0;
}
