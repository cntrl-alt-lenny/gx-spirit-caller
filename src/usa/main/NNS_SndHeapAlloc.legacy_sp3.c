#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern void *NNS_FndAllocFromFrmHeapEx(char *heap, int size, int alignment);
extern void *NNS_FndGetPrevListObject(FndList *list, void *object);

/* Takes 32-byte aligned memory from a sound heap. dispose, unless NULL, is called when it is
 * freed. */
void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose, int arg1,
    int arg2) {
    int blockSize = ((size + 0x1f) & ~0x1f) + sizeof(SndHeapBlock);
    SndHeapBlock *block = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, blockSize, 0x20);
    SndHeapSection *section;

    if (block == 0) {
        return 0;
    }
    section = NNS_FndGetPrevListObject(&heap->sectionList, 0);
    block->size = size;
    block->dispose = dispose;
    block->arg1 = arg1;
    block->arg2 = arg2;
    NNS_FndAppendListObject(&section->blocks, block);
    return block + 1;
}
