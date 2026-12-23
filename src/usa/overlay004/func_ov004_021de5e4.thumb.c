#pragma thumb on
#include "ov004_aoss.h"
/* The driver's handler: posts the message. */
void func_ov004_021de5e4(int message, int value) {
    OS_SendMessage(&data_ov004_02292190, (void *)message, 0);
}
