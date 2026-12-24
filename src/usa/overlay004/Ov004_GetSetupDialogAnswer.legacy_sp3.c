#include "ov004_wifi.h"

int Ov004_GetSetupDialogAnswer(void) {
    return gOv004_SetupDialog->selected;
}
