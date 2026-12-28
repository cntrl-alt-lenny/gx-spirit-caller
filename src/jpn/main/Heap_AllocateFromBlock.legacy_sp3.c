#include <nitro/mi.h>

#include "../game/library_objects.h"

typedef struct HeapRegion {
    unsigned int start, end;
} HeapRegion;
extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *block);
extern FndMBlock *InitMBlock(void **region, int signature);
extern FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous);
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);

void *Heap_AllocateFromBlock(FndExpHeapBody *h, FndMBlock *n, unsigned int addr, unsigned int size, unsigned short flag) {
    HeapRegion left, right, used;
    FndMBlock *prev;
    unsigned int base;
    FndMBlock *b;
    unsigned int count;
    unsigned int pad, group;
    GetRegionOfMBlock(&left, n);
    base = addr - 0x10;
    right.end = left.end;
    left.end = base;
    right.start = size + addr;
    prev = RemoveMBlock(&h->freeList, n);
    if (left.end - left.start < 0x10) left.end = left.start;
    else prev = InsertMBlock(&h->freeList, InitMBlock((void **)&left, 0x4652), prev);
    if (right.end - right.start < 0x10) right.start = right.end;
    else InsertMBlock(&h->freeList, InitMBlock((void **)&right, 0x4652), prev);
    count = right.start - left.end;
    if ((unsigned short)((unsigned int)((FndHeapHead *)h)[-1].flags & 0xff) & 1) Fill32(0, (void *)left.end, count);
    used.start = base;
    used.end = right.start;
    b = InitMBlock((void **)&used, 0x5544);
    b->attribute &= ~0x8000;
    b->attribute |= (flag & 1) << 15;
    pad = (unsigned short)((unsigned int)b - left.end);
    b->attribute &= ~0x7f00;
    b->attribute |= (pad & 0x7f) << 8;
    group = h->groupId;
    b->attribute &= ~0xff;
    group = (unsigned char)group;
    b->attribute |= group;
    InsertMBlock(&h->usedList, b, h->usedList.tail);
    return (void *)addr;
}







