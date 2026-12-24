#include "ov004_wifi.h"

int Ov004_IsStepBarMoving(void) {
    return gOv004_StepBar->task != 0;
}
