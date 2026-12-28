#include "../game/server_browser.h"

extern int Gs_ParseIpv4Address(char *text);
extern int GsServerList_SendNatId(struct GsServerList *list, unsigned int addr,
        unsigned short port, unsigned int value);

/* `host` is the text of an address. */
int GsBrowser_SendNatId(GsBrowser *browser, char *host, int port, int cookie) {
    return GsServerList_SendNatId(&browser->list, Gs_ParseIpv4Address(host),
                                  ((port >> 8) & 0xff) | ((port << 8) & 0xff00), cookie);
}
