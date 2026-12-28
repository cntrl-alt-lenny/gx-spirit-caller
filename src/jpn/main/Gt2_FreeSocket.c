#include "../game/datagrams.h"

extern int Gs_CloseSocket(int socket);
struct HashTable;
extern void GsHash_FreeTable(struct HashTable *table);
extern void DArray_FreeArray(struct DArray *array);
extern void GsMem_Free(void *block);
extern void Gs_ShutdownSocketsStub(void);

void Gt2_FreeSocket(Gt2Socket *self) {
    if (self->useCount != 0) {
        self->isFreePending = 1;
        return;
    }
    Gs_CloseSocket(self->handle);
    GsHash_FreeTable(self->connections);
    DArray_FreeArray(self->closedConnections);
    GsMem_Free(self);
    Gs_ShutdownSocketsStub();
}
