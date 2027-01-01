#include "game/cps_data.h"
#include "game/cps_link.h"
#include "game/network_packets.h"
#include "game/secure_session.h"
#include "game/thread_ops.h"
#include "game/cps_send_buffer.h"
#include <nitro/cps_soc.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

#include "game/cps.h"

extern void set_fixed_ip(void);
extern int dhcp_discover_server(void);
extern int dhcp_request_server(unsigned int *delay, int mode);
extern void dhcp_release_server(void);

/* What is known of our own address. */
enum { ADDRESS_NONE = 0, ADDRESS_READY = 1, ADDRESS_REBIND = 2, ADDRESS_FIXED = 3 };

/* Times in `now` and the ticks of the tables are in eighths of a second. */
#define ARP_ENTRY_LIFE 957      /* 120 s */
#define CONNECT_TIMEOUT 39      /* 5 s */
#define FRAGMENT_LIFE 239       /* 30 s */
#define GATEWAY_ARP_SECONDS 105

/* The network's housekeeping, on its own thread, once a second until gCPS_StopMaintenance: gets our
 * address by DHCP and renews it (`countdown` is in seconds), drops old ARP entries, asks for the
 * gateway again, ends connection attempts that take too long, wakes threads that wait for
 * data on a connection that is not open, frees IP packets that stay incomplete, and lets the SSL
 * part do its own. */
void CPS_RunNetworkMaintenance(void) {
    unsigned int countdown;
    int state, arpCountdown, firstDiscovery;
    u32 now;
    int i;
    CpsArpEntry *cache;
    OSThread *thread;
    CpsReassembly *entry;

    gCPS_StopMaintenance = 0;
    MI_CpuFill8(&gCpsMaintenanceSocket, 0, sizeof(gCpsMaintenanceSocket));
    gCpsMaintenanceSocket.receiveCapacity = 0x180;
    gCpsMaintenanceSocket.receiveBuffer = gCpsMaintenanceReceiveBuffer;
    gCpsMaintenanceSocket.sendCapacity = 0x180;
    gCpsMaintenanceSocket.sendBuffer = gCpsMaintenanceSendBuffer;
    CPS_SocRegister(&gCpsMaintenanceSocket);
    arpCountdown = 1;
    firstDiscovery = 1;
    countdown = 1;
    gCpsNetworkState = 1;
    state = ADDRESS_NONE;
    for (;;) {
        OS_Sleep(1000);
        if (gCPS_StopMaintenance) {
            break;
        }
        now = OS_GetTick() >> 16;
        if (gCpsLinkIsOnFunc()) {
            if (--countdown == 0) {
                if (gCpsStartMode & 1) {
                    if (state == ADDRESS_NONE) {
                        set_fixed_ip();
                        state = ADDRESS_READY;
                    }
                } else {
                    switch (state) {
                    case ADDRESS_NONE:
                        if (firstDiscovery) {
                            gCpsNetworkState = 2;
                            firstDiscovery = 0;
                        }
                        if (!dhcp_discover_server() || !dhcp_request_server(&countdown, 0)) {
                            set_fixed_ip();
                            state = ADDRESS_FIXED;
                        } else {
                            state = ADDRESS_READY;
                        }
                        break;
                    case ADDRESS_READY:
                        if (!dhcp_request_server(&countdown, 1)) {
                            if (countdown < 60) {
                                state = ADDRESS_REBIND;
                            }
                        }
                        break;
                    case ADDRESS_REBIND:
                        if (dhcp_request_server(&countdown, 2)) {
                            state = ADDRESS_READY;
                        } else if (countdown < 60) {
                            reset_network_vars(3);
                            state = ADDRESS_NONE;
                            countdown = 1;
                            arpCountdown = 1;
                        }
                        break;
                    case ADDRESS_FIXED: break;
                    }
                }
            }
        } else {
            reset_network_vars(1);
            state = ADDRESS_NONE;
            countdown = 1;
            arpCountdown = 1;
        }
        for (i = 0, cache = gArpCache; i < CPS_ARP_ENTRY_COUNT; cache++, i++) {
            if (cache->address) {
                if ((short)(now - cache->tick) > ARP_ENTRY_LIFE) {
                    cache->address = 0;
                }
            }
        }
        if (gGatewayIpAddress) {
            if (--arpCountdown == 0) {
                send_arprequest(gGatewayIpAddress);
                arpCountdown = GATEWAY_ARP_SECONDS;
            }
        }
        for (thread = gOsThreadInfo.list; thread; thread = thread->nextInList) {
            CpsSocket *socket = thread->socket;
            if (socket && socket->thread) {
                if (socket->state == CPS_STATE_SYN_RECEIVED &&
                    (int)(now - socket->connectTick) > CONNECT_TIMEOUT) {
                    socket->state = CPS_STATE_LISTEN;
                    socket->remotePort = socket->setRemotePort;
                    socket->remoteAddress = socket->setRemoteAddress;
                } else if (socket->state == CPS_STATE_SYN_SENT &&
                           (int)(now - socket->connectTick) > CONNECT_TIMEOUT) {
                    if (socket->wait == CPS_WAIT_OPEN) {
                        socket->state = CPS_STATE_CLOSED;
                        socket->wait = CPS_WAIT_NONE;
                        OS_WakeupThreadDirect(socket->thread);
                    }
                } else if (socket->state != CPS_STATE_ESTABLISHED && socket->wait == CPS_WAIT_STREAM) {
                    socket->wait = CPS_WAIT_NONE;
                    OS_WakeupThreadDirect(socket->thread);
                }
            }
        }
        for (i = 0, entry = gIpFragments; i < CPS_REASSEMBLY_COUNT; entry++, i++) {
            if (entry->count && (int)(now - entry->tick) > FRAGMENT_LIFE) {
                gCpsFree(entry->buffer);
                entry->count = 0;
            }
        }
        CPSi_SslPeriodical(now);
        if (gCpsScavengerCallback) {
            gCpsScavengerCallback();
        }
    }
    if (!(gCpsStartMode & 1) && state != ADDRESS_FIXED) {
        dhcp_release_server();
    }
    CPS_SocUnRegister();
}

