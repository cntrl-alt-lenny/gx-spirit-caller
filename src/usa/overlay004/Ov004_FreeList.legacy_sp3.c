#include "ov004_wifi.h"

void Ov004_FreeList(UiList *list) {
    Ov004_FreeAndClear(&list);
}
