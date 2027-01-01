#include "ov004_wifi.h"

void Ov004_ResetWh(void) {
    if (Ov004_StartWhReset() == 0) {
        Ov004_SetWhState(RADIO_FATAL);
    }
}
