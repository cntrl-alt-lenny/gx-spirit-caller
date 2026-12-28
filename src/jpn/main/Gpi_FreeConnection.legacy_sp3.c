#include "../game/buddy_service.h"

void Gpi_FreeConnection(GpConnection **connection) {
    GpConnection *c = *connection;

    Gpi_Disconnect(connection, 1);
    GsMem_Free(c->unk460);
    c->unk460 = 0;
    GsHash_FreeTable(c->profileList.table);
    GsMem_Free(c);
    *connection = 0;
}
