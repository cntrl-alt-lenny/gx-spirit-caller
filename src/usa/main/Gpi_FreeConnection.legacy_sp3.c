#include "../game/buddy_service.h"

void Gpi_FreeConnection(GpConnection **connection) {
    GpConnection *client = *connection;

    Gpi_Disconnect(connection, 1);
    GsMem_Free(client->unk460);
    client->unk460 = 0;
    GsHash_FreeTable(client->profileList.table);
    GsMem_Free(client);
    *connection = 0;
}
