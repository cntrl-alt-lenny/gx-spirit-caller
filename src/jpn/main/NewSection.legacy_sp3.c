#include <nnsys/fnd.h>

#include "../game/library_objects.h"
extern void *NNS_FndAllocFromFrmHeapEx(char *heap, int requested, int align);
extern void InitHeapSection(SndHeapSection *section);

int NewSection(SndHeap *p) {
    SndHeapSection *blk = NNS_FndAllocFromFrmHeapEx(p->frameHeap, sizeof(*blk), 4);

    if (blk == 0) {
        return 0;
    }
    InitHeapSection(blk);
    NNS_FndAppendListObject(&p->sectionList, blk);
    return 1;
}
