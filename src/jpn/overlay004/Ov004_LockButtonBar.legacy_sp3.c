#include "ov004_wifi.h"

/* A locked bar is seen, but gives no answer. */
void Ov004_LockButtonBar(void) {
    gOv004_ButtonBar->locked = TRUE;
}
