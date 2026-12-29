#include <nitro/mi.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"
#include "../game/dns_servers.h"

extern int gCpsNetworkState;
extern u32 gSubnetMask, gDhcpServerAddress, gGatewayIpAddress;
extern CpsReassembly gIpFragments[CPS_REASSEMBLY_COUNT];
extern void CPSi_SslCleanup(void);

void reset_network_vars(int networkState) {
    int hadAddress = gOwnIpAddress != 0;
    OSThread *thread;
    int i;
    CpsReassembly *entry;

    gCpsNetworkState = networkState;
    gOwnIpAddress = 0;
    gSubnetMask = 0;
    gGatewayIpAddress = 0;
    gDnsServers[0] = 0;
    gDnsServers[1] = 0;
    gDhcpServerAddress = 0;
    if (!hadAddress) {
        return;
    }
    MI_CpuFill8(gArpCache, 0, sizeof(gArpCache));
    for (thread = gOsThreadInfo.list; thread; thread = thread->nextInList) {
        CpsSocket *socket = thread->socket;

        if (socket && socket->thread) {
            if (socket->state != CPS_STATE_DATAGRAM && socket->state != CPS_STATE_PING) {
                socket->state = CPS_STATE_CLOSED;
            }
            if (socket->wait) {
                socket->wait = CPS_WAIT_NONE;
                OS_WakeupThreadDirect(socket->thread);
            }
        }
    }
    for (entry = gIpFragments, i = 0; i < CPS_REASSEMBLY_COUNT; i++, entry++) {
        if (entry->count) {
            gCpsFree(entry->buffer);
            entry->count = 0;
        }
    }
    CPSi_SslCleanup();
}
