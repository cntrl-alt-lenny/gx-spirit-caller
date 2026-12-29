/* NNSi_FndInitHeapHead: populate a record's first four fields from args (the
 * 5th, a byte, packed into the low byte of a bitfield word), then
 * apply it, lazily one-time-init a companion table, and finalize. */

#include "../game/heap_ops.h"
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

struct FndList;

extern int gRootHeapListInitialised;

union S0207d1e8_F20 {
    volatile int raw;
    struct {
        volatile unsigned int byte0 : 8;
        unsigned int rest : 24;
    } bits;
};

void NNSi_FndInitHeapHead(FndHeapHead *heap, int tag, void *start, void *end,
    unsigned short flags) {
    union S0207d1e8_F20 *option = (union S0207d1e8_F20 *)&heap->flags;

    heap->signature = tag;
    heap->start = start;
    heap->end = end;
    option->raw = 0;
    option->bits.byte0 = 0;
    option->raw |= (flags & 0xff);

    /* The child list lies inside FndHeapHead.unk04 at heap offset 0xc. */
    NNS_FndInitList((unsigned char *)heap + 0xc, 4);

    if (gRootHeapListInitialised == 0) {
        NNS_FndInitList(&gRootHeapList, 4);
        gRootHeapListInitialised = 1;
    }

    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}
