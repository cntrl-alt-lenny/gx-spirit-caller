/* nnsys/fnd_heap.h: NitroSystem: the general heap.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_FND_HEAP_H_
#define NNSYS_FND_HEAP_H_

#ifdef __cplusplus
extern "C" {
#endif

/* A negative alignment takes the memory from the end of the heap. */
void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int size, int alignment);
void NNS_FndFreeToExpHeap(void *heap, void *block);

#ifdef __cplusplus
}
#endif

#endif
