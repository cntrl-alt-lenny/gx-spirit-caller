#include "../game/server_record.h"

void GsServer_SetDataFlags(void *record, unsigned char state) {
    GsServer *server = record;
    server->state = state;
}
