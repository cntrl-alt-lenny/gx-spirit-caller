#include <nnsys/fnd.h>

#include "../game/library_objects.h"

void NNS_FndRemoveListObject(void *list, void *object) {
    FndList *objects = (FndList *)list;
    unsigned int offset = objects->linkOffset;
    FndLink *link = (FndLink *)((char *)object + offset);

    if (!link->prev) {
        objects->head = link->next;
    } else {
        ((FndLink *)((char *)link->prev + offset))->next = link->next;
    }
    if (!link->next) {
        objects->tail = link->prev;
    } else {
        FND_LINK(objects, link->next)->prev = link->prev;
    }
    link->prev = 0;
    link->next = 0;
    objects->count--;
}
