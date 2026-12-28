/* GsServer_HasPrivateAddress: returns 1 iff bit 1 of byte at `p+0x15` is set.
 *
 *     ldrb r0, [r0, #0x15]
 *     and  r0, r0, #0x2
 *     cmp  r0, #0x2
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     bx   lr
 */

#include "../game/server_browser.h"

int GsServer_HasPrivateAddress(GsServer *server) {
    return (server->listFlags & 2) == 2;
}
