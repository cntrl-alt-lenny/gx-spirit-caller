#include "ov004_wifi.h"

void Ov004_RunAccessPoints(void) {
    Ov004_ReadAccessPointsInput();
    Ov004_HandleAccessPointScrollBar();
    Ov004_HandleAccessPointsAnswer();
}
