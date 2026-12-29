#include "../game/destructor.h"
#include "../game/file_system.h"

#include <nitro/os_irq.h>

void FS_EndOverlay(FsOverlayInfo *range) {
    for (;;) {
        DestructorNode *head;
        DestructorNode *tail;
        unsigned start = (unsigned)range->ramStart;
        unsigned end = start + (range->ramSize + range->bssSize);

        head = 0;
        tail = 0;
        unsigned irq = OS_DisableIrq();
        DestructorNode *prev;
        DestructorNode *first = gGlobalDestructorChain;

        prev = 0;
        DestructorNode *node = first;
        while (node != 0) {
            DestructorNode *next;
            unsigned arg = (unsigned)node->obj;

            void (*cb)(void *);
            next = node->next;
            cb = node->dtor;
            if ((arg == 0 && (unsigned)cb >= start && (unsigned)cb < end) || (arg >= start &&
                arg < end)) {
                if (tail != 0) {
                    tail->next = node;
                } else {
                    head = node;
                }
                if (first == node) {
                    gGlobalDestructorChain = next;
                    first = next;
                }
                node->next = 0;
                tail = node;
                if (prev != 0) {
                    prev->next = next;
                }
            } else {
                prev = node;
            }
            node = next;
        }
        OS_RestoreIrq(irq);
        if (head == 0) {
            return;
        }
        do {
            void (*cb)(void *) = head->dtor;
            DestructorNode *next = head->next;

            if (cb != 0) {
                cb(head->obj);
            }
            head = next;
        } while (head != 0);
    }
}
