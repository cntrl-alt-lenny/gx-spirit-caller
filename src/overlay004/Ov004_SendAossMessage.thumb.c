#pragma thumb on
#include "ov004_aoss.h"

/* Sends a message to the access point, or to everybody before the access
 * point's network has been joined. */
void Ov004_SendAossMessage(void *message, int size, int target, int socket) {
    SocketAddress to;

    Ov004_AossMemset(&to, 0, sizeof(to));
    to.family = 2;
    to.port = Ov004_AossHtons(AOSS_PORT);
    to.address = Ov004_AossHtonl(gOv004_AossSession.address);
    if (target == 255 || gOv004_AossSession.joined == 0) {
        to.address = 0xffffffff;
    }
    Ov004_AossSendTo(socket, message, size, 0, &to, sizeof(to));
}
