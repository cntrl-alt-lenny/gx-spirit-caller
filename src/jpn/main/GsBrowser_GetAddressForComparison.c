#include "../game/server_browser.h"

/* Our public address, as the list server sees it. */
int GsBrowser_GetAddressForComparison(GsBrowser *browser) {
    return browser->list.publicAddress;
}
