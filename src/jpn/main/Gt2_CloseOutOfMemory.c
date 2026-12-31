/* Gt2_CloseOutOfMemory: C-42 — null-check + helper with literals.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl Gt2_NotifyPeerOfDisconnect(connection)
 *   cmp r0, #0; moveq r0, #0; popeq    ; orig HAS moveq -> use `return 0`
 *   mov r0, r4; mov r1, #1; mov r2, #4
 *   bl Gt2_CloseAndNotify(connection, 1, 4); pop
 */
#include "../game/datagrams.h"

int Gt2_CloseOutOfMemory(Gt2Connection *connection) {
    if (Gt2_NotifyPeerOfDisconnect(connection) == 0) {
        return 0;
    }
    return Gt2_CloseAndNotify(connection, GT2_OUT_OF_MEMORY, GT2_CLOSED_OUT_OF_MEMORY);
}
