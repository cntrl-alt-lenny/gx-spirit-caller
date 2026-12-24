#pragma thumb on
#include "ov004_aoss.h"

/* The driver's handler: posts the message. */
void Ov004_PostAossMessage(int message, int value) {
    OS_SendMessage(&gOv004_AossMessageQueue, (void *)message, 0);
}
