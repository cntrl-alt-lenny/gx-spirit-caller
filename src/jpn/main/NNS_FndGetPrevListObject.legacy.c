/* the object before `object` in a list, or the last one if `object` is 0. Each object keeps
 * its links `offset` bytes from its start. */
#include "../game/heap_ops.h"
#include "../game/library_objects.h"

void *NNS_FndGetPrevListObject(FndList *list, void *object) {
    if (object == 0) {
        return list->tail;
    }
    return ((FndLink *)((char *)object + list->linkOffset))->prev;
}
