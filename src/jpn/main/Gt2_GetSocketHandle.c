/* Gt2_GetSocketHandle: u32 getter at offset 0x0 (first-field accessor).
 *
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 */

#include "../game/peer_socket.h"

int Gt2_GetSocketHandle(void *p) {
    return *(int *)p;
}
