/* GsQuery_InitQueue: clear 3 fields with a volatile-forced reload between
 * stores. Sibling of OS_InitMutex.
 *
 *     mov r2, #0x0
 *     str r2, [r0, #0x4]
 *     ldr r1, [r0, #0x4]      ; volatile reload
 *     str r1, [r0, #0x0]
 *     str r2, [r0, #0x8]
 *     bx  lr
 *
 * The reload `ldr r1, [r0, #0x4]` after the immediately-prior store
 * is forced by reading a `volatile`-typed field — preserves the
 * load that mwcc would otherwise CSE-elide.
 */

#include "../game/server_browser.h"

void GsQuery_InitQueue(GsServerQueue *p) {
    GsServer *volatile *tail = &p->tail;

    *tail = 0;
    p->head = *tail;
    p->count = 0;
}
