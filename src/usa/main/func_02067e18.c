/* func_02067e18: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

#include "../game/datagrams.h"

int func_02067e18(GsQuery *query, GsServer *server, signed char *buffer, int size) {
    return 1;
}
