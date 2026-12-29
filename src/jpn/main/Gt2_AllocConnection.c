/* Gt2_AllocConnection: thunk — `GsMem_Alloc(0xa0, b, c, d)`. */
#include "../game/peer_socket.h"

void *Gt2_AllocConnection(void) {
    return GsMem_Alloc(0xa0);
}
