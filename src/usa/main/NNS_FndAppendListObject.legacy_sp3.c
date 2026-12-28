#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern void SetFirstObject(FndList *list, void *object);

void NNS_FndAppendListObject(void *list, void *object) {
    if (((FndList *)list)->head == 0) {
        SetFirstObject((FndList *)list, object);
        return;
    }
    {
        FndLink *link = FND_LINK((FndList *)list, object);

        link->prev = ((FndList *)list)->tail;
        link->next = 0;
    }
    FND_LINK((FndList *)list, ((FndList *)list)->tail)->next = object;
    ((FndList *)list)->tail = object;
    ((FndList *)list)->count++;
}
