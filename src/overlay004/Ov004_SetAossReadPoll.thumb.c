#pragma thumb on
#include "ov004_aoss.h"

/* Asks for the readable event of a socket. */
void Ov004_SetAossReadPoll(int socket, PollFd *poll) {
    poll->socket = socket;
    poll->events = 1;
}
