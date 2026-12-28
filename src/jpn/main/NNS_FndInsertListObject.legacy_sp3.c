#include <nnsys/fnd.h>
#include "game/library_objects.h"

extern void NNS_FndPrependListObject(FndList *list, void *object);

/* Puts object in front of before; at the end when before is NULL. */
void NNS_FndInsertListObject(void *list, void *before, void *object) {
    if (before == 0) {
        NNS_FndAppendListObject(list, object);
        return;
    }
    if (before == ((FndList *)list)->head) {
        NNS_FndPrependListObject((FndList *)list, object);
        return;
    }
    {
        unsigned short offset = ((FndList *)list)->linkOffset;
        FndLink *beforeLink = (FndLink *)((char *)before + offset);
        FndLink *objectLink = (FndLink *)((char *)object + offset);
        void *prev = beforeLink->prev;

        objectLink->prev = prev;
        objectLink->next = before;
        ((FndLink *)((char *)prev + offset))->next = object;
        /* The offset is read from memory again. */
        offset = *(volatile unsigned short *)&((FndList *)list)->linkOffset;
        ((FndLink *)((char *)before + offset))->prev = object;
        ((FndList *)list)->count++;
    }
}
