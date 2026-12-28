#include "../game/server_browser.h"

GsServer *GsBrowser_GetServer(GsBrowser *browser, int index) {
    return GsServerList_GetServer(&browser->list, index);
}
