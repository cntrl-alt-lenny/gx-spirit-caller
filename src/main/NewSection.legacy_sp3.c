#include <nnsys/fnd.h>

struct Pool { void *heap; char list[0x10]; };

extern void *NNS_FndAllocFromFrmHeapEx(void *heap, int size, int align);
extern void InitHeapSection(void *blk);

int NewSection(struct Pool *p)
{
    void *blk = NNS_FndAllocFromFrmHeapEx(p->heap, 0x14, 4);
    if (blk == 0) {
        return 0;
    }
    InitHeapSection(blk);
    NNS_FndAppendListObject(p->list, blk);
    return 1;
}
