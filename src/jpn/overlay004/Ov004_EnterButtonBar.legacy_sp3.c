#include "ov004_wifi.h"

/* Opens the button bar if the screen before asked for it. */
void Ov004_EnterButtonBar(int layout) {
    int entry;

    Ov004_GetScreenEntry(0, &entry);
    if (entry == UI_BAR_OPEN) {
        Ov004_OpenButtonBar(layout);
    }
}
