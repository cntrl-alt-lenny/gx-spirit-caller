#include "ov004_wifi.h"

void Ov004_AddFirstNode(UiList *list, void *node) {
    Ov004_InsertNode(list->first.next, node);
}
