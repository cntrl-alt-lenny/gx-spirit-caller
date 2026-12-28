#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern void NNS_FndPrependListObject(FndList *list, void *object);

/* Puts object in front of before; at the end when before is NULL. */
void NNS_FndInsertListObject(FndList *list, void *before, void *object) {
    if (before == 0) {
        NNS_FndAppendListObject(list, object);
        return;
    }
    if (before == list->head) {
        NNS_FndPrependListObject(list, object);
        return;
    }
    {
        unsigned short offset = list->linkOffset;
        FndLink *beforeLink = (FndLink *)((char *)before + offset);
        FndLink *objectLink = (FndLink *)((char *)object + offset);
        void *prev = beforeLink->prev;

        objectLink->prev = prev;
        objectLink->next = before;
        ((FndLink *)((char *)prev + offset))->next = object;
        /* The offset is read from memory again. */
        offset = *(volatile unsigned short *)&list->linkOffset;
        ((FndLink *)((char *)before + offset))->prev = object;
        list->count++;
    }
}
