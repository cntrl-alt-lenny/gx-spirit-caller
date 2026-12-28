/* RecycleRegion: return a free range to the heap list: merge it with the
 * block that ends where it starts and the block that starts where it ends,
 * then re-create a block header for the merged span (0 when under 0x10). */
#include "../game/library_objects.h"

typedef struct HeapRegion {
    unsigned int start, end;
} HeapRegion;
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);
extern struct FndMBlock *InitMBlock(void **region, int signature);
extern FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous);

int RecycleRegion(FndMBlockList *h, HeapRegion *r) {
    HeapRegion t;
    FndMBlock *n;
    FndMBlock *prev;

    t = *r;
    n = h->head;
    prev = 0;
    if (n != 0) {
        do {
            if ((unsigned int)n < r->start) {
                prev = n;
            } else {
                if ((unsigned int)n == r->end) {
                    t.end = n->size + (unsigned int)(n + 1);
                    RemoveMBlock(h, n);
                }
                break;
            }
            n = n->next;
        } while (n != 0);
    }
    if (prev != 0) {
        unsigned int e;
        e = prev->size + (unsigned int)(prev + 1);
        if (e == r->start) {
            t.start = (unsigned int)prev;
            prev = RemoveMBlock(h, prev);
        }
    }
    if (t.end - t.start < 0x10) {
        return 0;
    }
    InsertMBlock(h, InitMBlock((void **)&t, 0x4652), prev);
    return 1;
}
