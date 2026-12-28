#include "../game/server_browser.h"

int GsBrowser_GetServerCount(GsBrowser *browser) {
    return GsServerList_GetServerCount(&browser->list);
}
