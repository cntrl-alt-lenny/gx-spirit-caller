#include "../game/buddy_service.h"

int Gpi_InitProfileTable(GpConnection **connection) {
    GpConnection *c = *connection;

    c->profileList.numBuddies = 0;
    c->profileList.count = 0;
    c->profileList.table = GsHash_CreateTableDefault(sizeof(GpProfile), 4, Gpi_HashProfileId,
                                                     Gpi_CompareProfileIds, Gpi_FreeProfileFields);
    return c->profileList.table != 0;
}
