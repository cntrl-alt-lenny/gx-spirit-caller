/* GsQuery_HandleReplySocketStub: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

#include "../game/datagrams.h"

int GsQuery_HandleReplySocketStub(GsQuery *query, GsServer *server, signed char *buffer, int size) {
    return 1;
}
