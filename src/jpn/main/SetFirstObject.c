#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Makes object the only one of an empty list. */
void SetFirstObject(FndList *list, void *object) {
    FndLink *link = FND_LINK(list, object);

    link->next = 0;
    link->prev = 0;
    list->head = object;
    list->tail = object;
    list->count++;
}
