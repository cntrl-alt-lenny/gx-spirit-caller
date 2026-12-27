/* NNSi_FndInitHeapHead: populate a record's first four fields from args (the
 * 5th, a byte, packed into the low byte of a bitfield word), then
 * apply it, lazily one-time-init a companion table, and finalize. */

#include <nnsys/fnd.h>

extern void *FindListContainHeap(void *key);

extern int data_021a08d0;
extern unsigned char data_021a08d4[];

union S0207d1e8_F20 {
    volatile int raw;
    struct {
        volatile unsigned int byte0 : 8;
        unsigned int rest : 24;
    } bits;
};

struct S0207d1e8_Obj {
    int f_0;    /* +0x0 */
    unsigned char _pad_4[0x18 - 0x4];
    void *f_18;     /* +0x18 */
    void *f_1c;       /* +0x1c */
    union S0207d1e8_F20 f_20;   /* +0x20 */
};

void NNSi_FndInitHeapHead(struct S0207d1e8_Obj *heap, int tag, void *start, void *end,
    unsigned short flags) {
    heap->f_0 = tag;
    heap->f_18 = start;
    heap->f_1c = end;
    heap->f_20.raw = 0;
    heap->f_20.bits.byte0 = 0;
    heap->f_20.raw |= (flags & 0xff);

    NNS_FndInitList((unsigned char *)heap + 0xc, 4);

    if (data_021a08d0 == 0) {
        NNS_FndInitList(data_021a08d4, 4);
        data_021a08d0 = 1;
    }

    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}
