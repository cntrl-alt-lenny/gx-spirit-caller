#pragma thumb on
#include "ov004_aoss.h"
/* The driver's handler: posts the message. */
void func_ov004_021de7f8(int message, int value) {
    OS_SendMessage(&data_ov004_022923f0, (void *)message, 0);
}
