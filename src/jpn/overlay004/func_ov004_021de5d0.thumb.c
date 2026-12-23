#pragma thumb on
#include "ov004_aoss.h"
/* The alarm: posts the message it was set with. */
void func_ov004_021de5d0(void *message) {
    OS_SendMessage(&data_ov004_02292190, message, 0);
}
