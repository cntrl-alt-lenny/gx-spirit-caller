#include "ov004_wifi.h"

void Ov004_RunMoveAbout(void) {
    Ov004_ReadMoveAboutInput();
    Ov004_UpdateMoveAbout();
    Ov004_HandleMoveAboutAnswer();
}
