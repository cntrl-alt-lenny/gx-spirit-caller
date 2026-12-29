#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

/* closesocket. */
void Ov004_AossCloseSocket(int socket) {
    SOC_CloseSocket(socket);
}
