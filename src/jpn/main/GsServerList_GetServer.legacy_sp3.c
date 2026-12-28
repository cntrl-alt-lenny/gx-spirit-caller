#include "../game/server_browser.h"

GsServer *GsServerList_GetServer(GsServerList *list, int index) {
    return *(GsServer **)DArray_GetItem(list->servers, index);
}
