#include "../game/library_objects.h"

extern void SetFirstObject(FndList *list, void *object);

void NNS_FndPrependListObject(FndList *list, void *object) {
    if (list->head == 0) {
        SetFirstObject(list, object);
        return;
    }
    {
        FndLink *link = FND_LINK(list, object);

        link->prev = 0;
        link->next = list->head;
    }
    FND_LINK(list, list->head)->prev = object;
    list->head = object;
    list->count++;
}
