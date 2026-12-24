#include "ov004_wifi_task.h"

/* Returns 0 for an index outside the Wi-Fi text table. */
char *Ov004_GetWifiText(int unused, int index) {
    if (index < 0 || index >= WIFI_TEXTS) {
        return 0;
    }
    return GameText_Get(index + TEXT_WIFI);
}
