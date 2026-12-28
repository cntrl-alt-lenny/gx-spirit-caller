#include "../game/library_objects.h"

void *NNS_FndGetNextListObject(void *list, void *object) {
    FndList *objects = list;

    if (object == 0) {
        return objects->head;
    }
    return FND_LINK(objects, object)->next;
}
