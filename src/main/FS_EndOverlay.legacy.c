#include "game/destructor.h"
#include "game/file_system.h"

#include <nitro/os_irq.h>

/* Runs the destructors of all objects that lie in the overlay, and those without an object whose
 * function lies there. They are first taken out of the chain into a list of their own. After that
 * it starts again, until it finds none. */
void FS_EndOverlay(FsOverlayInfo *overlay) {
    for (;;) {
        DestructorNode *head;
        DestructorNode *tail;
        unsigned start = (unsigned)overlay->ramStart;
        unsigned end = start + (overlay->ramSize + overlay->bssSize);

        head = 0;
        tail = 0;
        unsigned irq = OS_DisableIrq();
        DestructorNode *prev;
        DestructorNode *first = gGlobalDestructorChain;

        prev = 0;
        DestructorNode *node = first;
        while (node != 0) {
            DestructorNode *next;
            unsigned object = (unsigned)node->obj;

            void (*destructor)(void *);
            next = node->next;
            destructor = node->dtor;
            if ((object == 0 && (unsigned)destructor >= start && (unsigned)destructor < end) ||
                (object >= start && object < end)) {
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
            void (*destructor)(void *) = head->dtor;
            DestructorNode *next = head->next;

            if (destructor != 0) {
                destructor(head->obj);
            }
            head = next;
        } while (head != 0);
    }
}
