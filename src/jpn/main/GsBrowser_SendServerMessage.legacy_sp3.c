#include "../game/server_browser.h"

extern int Gs_ParseIpv4Address(char *text);

/* `host` is the text of an address. */
int GsBrowser_SendServerMessage(GsBrowser *browser, char *host, int port, void *data, int size) {
    return GsServerList_SendDirectedMessage(&browser->list, Gs_ParseIpv4Address(host),
                                            ((port >> 8) & 0xff) | ((port << 8) & 0xff00), data,
                                            size);
}
