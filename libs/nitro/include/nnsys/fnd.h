/* nnsys/fnd.h: NitroSystem: linked lists and allocators.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_FND_H_
#define NNSYS_FND_H_

#ifdef __cplusplus
extern "C" {
#endif

/* object == NULL gives the first one. */
void *NNS_FndGetNextListObject(void *list, void *object);
void NNS_FndAppendListObject(void *list, void *object);
void NNS_FndRemoveListObject(void *list, void *object);
void NNS_FndInitAllocatorForExpHeap(void *allocator, void *heap, int alignment);
/* `linkOffset`: where the two pointers of the list stand in each object. */
void NNS_FndInitList(void *list, unsigned short linkOffset);

#ifdef __cplusplus
}
#endif

#endif
