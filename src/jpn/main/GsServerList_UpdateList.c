#include "../game/server_browser.h"

/* One step of the list, by its state. */
int GsServerList_UpdateList(GsServerList *list) {
    GsServerList_FreeRemovedServers(list);
    switch (list->state) {
    case GS_LIST_CONNECTED:
    case GS_LIST_RECEIVING:
        return GsServerList_ReadListStream(list);
    case GS_LIST_LOCAL:
        return GsServerList_ReceiveDatagrams(list);
    case GS_LIST_DISCONNECTED:
        break;
    }
    return GS_LIST_OK;
}
