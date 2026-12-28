#include "../game/server_browser.h"

#include <runtime/stdio.h>
#include <runtime/string.h>

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct HostEntry {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} HostEntry;

struct BytePair {
    u8 bytes[2];
};

extern const char *gGsListServerHostOverride;
extern char gGsServerListHostFormat[];

extern int GsServerList_HashName(const signed char *s, unsigned int divisor);
extern int Gs_ParseIpv4Address(char *text);
extern HostEntry *SOC_GetHostByName(char *name);
extern int Gs_CloseSocket(int socket);

int GsServerList_ConnectToListServer(GsServerList *list) {
    GsSockAddr address;
    char hostName[0x80];
    struct BytePair *dst;
    const struct BytePair *src;
    int hash;
    HostEntry *host;

    hash = GsServerList_HashName((const signed char *)list->gameName, 20);
    if (gGsListServerHostOverride != 0) {
        strcpy(hostName, gGsListServerHostOverride);
    } else {
        sprintf(hostName, gGsServerListHostFormat, list->gameName, hash);
    }
    address.family = 2;
    address.port = 0xee70;
    address.address = Gs_ParseIpv4Address(hostName);
    if (address.address == -1) {
        host = SOC_GetHostByName(hostName);
        if (host == 0) {
            return GS_LIST_LOOKUP_ERROR;
        }
        dst = (struct BytePair *)&address.address;
        src = (const struct BytePair *)*host->addr_list;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    if (list->socket == -1) {
        list->socket = Gs_OpenSocket(2, 1, 0);
        if (list->socket == -1) {
            return GS_LIST_SOCKET_ERROR;
        }
    }
    if (Gs_ConnectSocket(list->socket, &address, sizeof(address)) == 0) {
        return GS_LIST_OK;
    }
    Gs_CloseSocket(list->socket);
    list->socket = -1;
    return GS_LIST_CONNECTION_ERROR;
}
