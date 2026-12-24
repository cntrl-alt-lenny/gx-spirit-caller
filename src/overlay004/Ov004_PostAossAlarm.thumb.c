#pragma thumb on
#include "ov004_aoss.h"

/* The alarm: posts the message it was set with. */
void Ov004_PostAossAlarm(void *message) {
    OS_SendMessage(&gOv004_AossMessageQueue, message, 0);
}
