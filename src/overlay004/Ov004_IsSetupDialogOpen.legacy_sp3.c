#include "ov004_wifi.h"

int Ov004_IsSetupDialogOpen(void) {
    return gOv004_SetupDialog != 0;
}
