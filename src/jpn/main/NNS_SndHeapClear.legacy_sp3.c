#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern void EraseSync(void);

/* Dispose blocks in reverse allocation order. Synchronise once if any callback ran. */
void NNS_SndHeapClear(SndHeap *heap) {
    SndHeapSection *section;
    SndHeapBlock *block;
    int disposed = 0;

    section = NNS_FndGetPrevListObject(&heap->sectionList, 0);
    while (section) {
        block = NNS_FndGetPrevListObject(&section->blocks, 0);
        while (block) {
            if (block->dispose) {
                block->dispose(block + 1, block->size, block->arg1, block->arg2);
                disposed = 1;
            }
            block = NNS_FndGetPrevListObject(&section->blocks, block);
        }
        NNS_FndRemoveListObject(&heap->sectionList, section);
        section = NNS_FndGetPrevListObject(&heap->sectionList, 0);
    }
    NNS_FndFreeToFrmHeap(heap->frameHeap, 3);
    if (disposed) {
        EraseSync();
    }
    NewSection(heap);
}
