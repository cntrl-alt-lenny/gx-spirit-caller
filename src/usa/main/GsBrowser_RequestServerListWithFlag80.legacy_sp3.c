/* GsBrowser_RequestServerListWithFlag80: GsBrowser_RequestServerList with the flags 0x80. */
#include "../game/server_browser.h"

int GsBrowser_RequestServerListWithFlag80(GsBrowser *browser, int async, int disconnectOnComplete,
                                          unsigned char *keys, int numKeys, const char *filter,
                                          int maxServers) {
    return GsBrowser_RequestServerList(browser, async, disconnectOnComplete, keys, numKeys, filter,
                                       GS_OPTION_LIMIT, maxServers);
}
