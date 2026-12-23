#pragma thumb on
#include "ov004_aoss.h"
/* The alarm: posts the message it was set with. */
void func_ov004_021de7e4(void *message) {
    OS_SendMessage(&data_ov004_022923f0, message, 0);
}
