#include "../game/server_record.h"

void GsServer_SetListFlags(void *record, unsigned char listFlags) {
    GsServer *server = record;
    server->listFlags = listFlags;
}
