#pragma thumb on
#include "ov004_aoss.h"
/* Sends a message to the access point, or to everybody before the access
 * point's network has been joined. */
void func_ov004_021dc350(void *message, int size, int target, int socket) {
    AossSockaddr to;
    func_ov004_021dbe5c(&to, 0, sizeof(to));
    to.family = 2;
    to.port = func_ov004_021dbd6c(0x5790);
    to.address = func_ov004_021dbd84(data_ov004_02291630.address);
    if (target == 255 || data_ov004_02291630.joined == 0) to.address = 0xffffffff;
    func_ov004_021dbddc(socket, message, size, 0, &to, sizeof(to));
}
