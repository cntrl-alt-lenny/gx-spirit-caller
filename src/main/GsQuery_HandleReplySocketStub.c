/* Does nothing with the reply; always 1. */

#include "game/datagrams.h"

int GsQuery_HandleReplySocketStub(GsQuery *query, GsServer *server, signed char *buffer, int size) {
    return 1;
}
