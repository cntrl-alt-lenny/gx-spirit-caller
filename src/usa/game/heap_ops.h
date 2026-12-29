#ifndef GAME_HEAP_OPS_H_
#define GAME_HEAP_OPS_H_

#include "../game/library_objects.h"

/* Allocate and release heap blocks and manage object lists. */

extern void *AllocFromHead_expheap(FndHeapHead *heap, unsigned int size, unsigned int alignment);
extern void *AllocFromHead_frmheap(FndFrmHeapBody *a, unsigned int size, unsigned int align);
extern void *AllocFromTail_expheap(FndHeapHead *h, unsigned int size, unsigned int align);
extern void *AllocFromTail_frmheap(FndFrmHeapBody *a, unsigned int size, unsigned int align);
extern FndHeapHead *FindContainHeap(FndList *node, void *key);
extern FndList *FindListContainHeap(void *key);
extern void FreeHead(FndHeapHead *heap);
extern void FreeTail(FndHeapHead *heap);
extern void *Heap_AllocateFromBlock(FndExpHeapBody *h, FndMBlock *n, unsigned int addr,
    unsigned int size, unsigned short flag);
extern void Heap_Finalise(void *p);
extern unsigned int Heap_GetBlockGroup(unsigned short *p);
extern int Heap_GetBlockSize(void *block);
extern unsigned short Heap_SetAllocationGroup(FndHeapHead *heap, unsigned short group);
extern int Heap_SetBestFit(FndHeapHead *heap, int bestFit);
extern int Heap_TrimUnusedTail(FndHeapHead *heap);
extern void Heap_VisitAllocatedBlocks(FndHeapHead *head, void (*fn)(void *block, void *heap,
    int group), int arg);
extern void *InitExpHeap(FndHeapHead *heap, void *end, unsigned short flags);
extern void *InitFrameHeap(FndHeapHead *heap, void *end, unsigned short flags);
extern int InitHeap(SndHeap *p, void *heap);
extern void InitHeapSection(SndHeapSection *section);
extern FndMBlock *InitMBlock(void **region, int signature);
extern FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous);
extern void *NNS_FndAllocFromFrmHeapEx(char *heap, int requested, int align);
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags);
extern void *NNS_FndCreateFrmHeapEx(void *memory, unsigned int len, unsigned short arg);
extern void NNS_FndDestroyFrmHeap(void *p);
extern void NNS_FndFreeToFrmHeap(void *p, int flags);
extern void *NNS_FndGetPrevListObject(FndList *list, void *object);
extern void NNS_FndInsertListObject(FndList *list, void *before, void *object);
extern void NNS_FndPrependListObject(FndList *list, void *object);
extern void NNSi_FndFinalizeHeap(void *heap);
extern void NNSi_FndInitHeapHead(FndHeapHead *heap, int tag, void *start, void *end,
    unsigned short flags);
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);
extern void SetFirstObject(FndList *list, void *object);

#endif /* GAME_HEAP_OPS_H_ */
