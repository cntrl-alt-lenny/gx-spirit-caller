#include "ov004_wifi.h"

/* What the console that was found says about itself. */
PlayerLabel *Ov004_GetMoveConsole(void) {
    return &gOv004_SettingsMove->consoleInfo;
}
