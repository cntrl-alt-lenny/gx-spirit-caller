#include "ov004_wifi.h"

void Ov004_HandleWhReset(WmEvent *event) {
    if (event->head.error != 0) {
        Ov004_SetWhState(9);
        Ov004_SetWhError(event->head.error);
        return;
    }
    Ov004_SetWhState(1);
}
