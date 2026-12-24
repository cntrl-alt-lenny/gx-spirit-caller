/* Memory_FreeIfGroup: frees a block if it belongs to the group, and counts it. func_0207d238 calls it for
 * each block of a heap. */
#include <nnsys/fnd_heap.h>

extern int func_0207d21c(void *block);

typedef struct {
    char _pad[0x18];
    int f_18;
} sysw_020068b4_t;

extern sysw_020068b4_t data_02104e3c;

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != func_0207d21c(block)) {
        return;
    }
    data_02104e3c.f_18--;
    NNS_FndFreeToExpHeap(heap, block);
}
