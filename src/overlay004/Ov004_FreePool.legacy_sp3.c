#include "ov004_wifi.h"

void Ov004_FreePool(UiPool *pool) {
    Ov004_FreeAndClear(&pool);
}
