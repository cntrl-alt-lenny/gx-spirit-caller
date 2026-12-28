#include "../game/server_browser.h"

void GsServerList_InitServerArray(GsServerList *self) {
    self->servers = DArray_CreateArray(4, 100, 0);
    self->removedServers = 0;
}
