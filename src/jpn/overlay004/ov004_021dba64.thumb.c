#pragma thumb on
#include "ov004_aoss.h"
/* Asks for the readable event of a socket. */
void func_ov004_021dba64(int socket, AossPoll *poll) {
    poll->socket = socket;
    poll->events = 1;
}
