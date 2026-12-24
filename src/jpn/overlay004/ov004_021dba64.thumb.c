#pragma thumb on
#include "ov004_aoss.h"

/* Asks for the readable event of a socket. */
void Ov004_AossFdSet(int socket, AossPoll *poll) {
    poll->socket = socket;
    poll->events = 1;
}
