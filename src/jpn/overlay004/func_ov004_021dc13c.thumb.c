#pragma thumb on
#include "ov004_aoss.h"
/* Sends a message to the access point, or to everybody before the access
 * point's network has been joined. */
void func_ov004_021dc13c(void *message, int size, int target, int socket) {
    AossSockaddr to;
    func_ov004_021dbc48(&to, 0, sizeof(to));
    to.family = 2;
    to.port = func_ov004_021dbb58(0x5790);
    to.address = func_ov004_021dbb70(data_ov004_022913d0.address);
    if (target == 255 || data_ov004_022913d0.joined == 0) to.address = 0xffffffff;
    func_ov004_021dbbc8(socket, message, size, 0, &to, sizeof(to));
}
