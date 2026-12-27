#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_CloseSocket(int socket);

/* closesocket. */
void Ov004_AossCloseSocket(int socket) {
    SOC_CloseSocket(socket);
}
