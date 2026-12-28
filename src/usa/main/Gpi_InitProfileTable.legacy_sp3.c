#include "../game/buddy_service.h"

extern void *GsHash_CreateTableDefault(int size, int buckets, int (*hash)(int *key, int size),
                           int (*compare)(int *a, int *b), void (*release)(GpProfile *profile));
extern int Gpi_HashProfileId(int *key, int size);
extern int Gpi_CompareProfileIds(int *a, int *b);

int Gpi_InitProfileTable(GpConnection **connection) {
    GpConnection *c = *connection;

    c->profileList.numBuddies = 0;
    c->profileList.count = 0;
    c->profileList.table = GsHash_CreateTableDefault(sizeof(GpProfile), 4, Gpi_HashProfileId,
                                                     Gpi_CompareProfileIds, Gpi_FreeProfileFields);
    return c->profileList.table != 0;
}
