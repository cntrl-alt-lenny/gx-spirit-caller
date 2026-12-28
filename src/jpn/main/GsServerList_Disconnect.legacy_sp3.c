#include "../game/server_browser.h"

extern int Gs_CloseSocket(int socket);

void GsServerList_Disconnect(GsServerList *list) {
    if (list->inBuffer != 0) GsMem_Free(list->inBuffer);
    list->inBuffer = 0;
    list->inBufferLength = 0;
    if (list->socket != -1) Gs_CloseSocket(list->socket);
    list->socket = -1;
    list->state = GS_LIST_DISCONNECTED;
    GsServerList_FreeKeyTable(list);
    list->expectedCount = -1;
    GsServerList_ReleaseSharedValues(list);
}
