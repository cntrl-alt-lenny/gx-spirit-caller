#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern void *NNS_FndAllocFromFrmHeapEx(char *heap, int requested, int align);
extern void *NNS_FndGetPrevListObject(FndList *list, void *object);

/* Keep the disposal callback and its arguments in the block before the aligned data. */
void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
    int disposeArg1, int disposeArg2) {
    int blockSize = ((size + 0x1f) & ~0x1f) + sizeof(SndHeapBlock);
    SndHeapBlock *block = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, blockSize, 0x20);
    SndHeapSection *section;

    if (block == 0) {
        return 0;
    }
    section = NNS_FndGetPrevListObject(&heap->sectionList, 0);
    block->size = size;
    block->dispose = dispose;
    block->arg1 = disposeArg1;
    block->arg2 = disposeArg2;
    NNS_FndAppendListObject(&section->blocks, block);
    return block + 1;
}
