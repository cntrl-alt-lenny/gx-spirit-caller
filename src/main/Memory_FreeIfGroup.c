/* Memory_FreeIfGroup: frees a block if it belongs to the group, and counts it. func_0207d320 calls it for
 * each block of a heap. */
#include <nnsys/fnd_heap.h>

extern int func_0207d304(void *block);

typedef struct {
    char _pad[0x18];
    int f_18;
} sysw_020068b4_t;

extern sysw_020068b4_t data_02104f1c;

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != func_0207d304(block)) {
        return;
    }
    data_02104f1c.f_18--;
    NNS_FndFreeToExpHeap(heap, block);
}
