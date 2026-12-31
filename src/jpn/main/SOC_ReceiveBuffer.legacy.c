#include "../game/socket_service.h"
#include "../game/sockets.h"

/* SOCLi_ReadFrom without asking who has sent the data. */
int SOC_ReceiveBuffer(Socket *socket, int buffer, int size, int flags) {
    return SOCLi_ReadFrom(socket, buffer, size, 0, 0, flags);
}
