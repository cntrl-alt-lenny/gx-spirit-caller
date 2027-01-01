/* The plain socket behind a Gt2 socket, the first member of its record. */

#include "game/peer_socket.h"

int Gt2_GetSocketHandle(void *p) {
    return *(int *)p;
}
