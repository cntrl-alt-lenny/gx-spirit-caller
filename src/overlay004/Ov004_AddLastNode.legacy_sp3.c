#include "ov004_wifi.h"

void Ov004_AddLastNode(UiList *list, void *node) {
    Ov004_InsertNode(&list->last, node);
}
