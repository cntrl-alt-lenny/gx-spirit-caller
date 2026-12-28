#include "../game/server_browser.h"

int GsServerList_GetServerCount(GsServerList *list) {
    return DArray_GetCount(list->servers);
}
