#include "../game/library_objects.h"

void NNS_FndInitList(FndList *p, unsigned short v) {
    p->head = 0;
    p->tail = 0;
    p->count = 0;
    p->linkOffset = v;
}
