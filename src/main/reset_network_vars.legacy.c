#include <nitro/mi.h>
#include <nitro/os_sync.h>

typedef struct {
    char pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;

typedef struct {
    ctx_020919d8_t *ctx;
    int active;
    unsigned char state;
} Conn;

typedef struct Node {
    char pad[0x68];
    struct Node *next;
    char pad6c[0x38];
    Conn *conn;
} Node;

typedef struct {
    char pad[8];
    Node *head;
} List;

typedef struct {
    char pad[4];
    unsigned short active;
    char pad6[0x2e];
    void *arg;
} Entry;

extern int gOwnIpAddress, data_0219eed8, gSubnetMask, gDhcpServerAddress, gGatewayIpAddress;
extern struct {
    int a, b;
} gDnsServers;

extern char gArpCache[];
extern List gOsThreadInfo;
extern Entry gIpFragments[8];
extern void (*gCpsFree)(void *);
extern void CPSi_SslCleanup(void);

void reset_network_vars(int arg) {
    int was_active = gOwnIpAddress != 0;
    Node *node;
    int i;
    Entry *entry;

    data_0219eed8 = arg;
    gOwnIpAddress = 0;
    gSubnetMask = 0;
    gGatewayIpAddress = 0;
    gDnsServers.a = 0;
    gDnsServers.b = 0;
    gDhcpServerAddress = 0;
    if (!was_active) {
        return;
    }
    MI_CpuFill8(gArpCache, 0, 0x60);
    for (node = gOsThreadInfo.head; node; node = node->next) {
        Conn *conn = node->conn;

        if (conn && conn->ctx) {
            if (conn->state != 10 && conn->state != 11) {
                conn->state = 0;
            }
            if (conn->active) {
                conn->active = 0;
                OS_WakeupThreadDirect(conn->ctx);
            }
        }
    }
    for (entry = gIpFragments, i = 0; i < 8; i++, entry++) {
        if (entry->active) {
            gCpsFree(entry->arg);
            entry->active = 0;
        }
    }
    CPSi_SslCleanup();
}
