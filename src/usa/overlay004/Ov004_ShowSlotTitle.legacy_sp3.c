#include "ov004_wifi.h"

/* The title for the connection being set up. */
void Ov004_ShowSlotTitle(void) {
    Ov004_ShowTitle(Ov004_GetProfile()->slot + UI_TITLE_SLOT_1);
}
