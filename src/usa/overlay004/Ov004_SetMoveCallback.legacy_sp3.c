#include "ov004_wifi.h"

void Ov004_SetMoveCallback(void (*callback)(int event)) {
    gOv004_SettingsMove->callback = callback;
}
