#include <nnsys/fnd.h>

struct Pool {
    void *heap;
    char list[0x10];
};
extern int NewSection(struct Pool *p);

int InitHeap(struct Pool *p, void *heap) {
    NNS_FndInitList(p->list, 0xc);
    p->heap = heap;
    if (NewSection(p) != 0) {
        return 1;
    }
    return 0;
}
