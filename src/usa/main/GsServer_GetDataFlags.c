#include "../game/server_record.h"

unsigned char GsServer_GetDataFlags(void *record) {
    GsServer *server = record;
    return server->state;
}
