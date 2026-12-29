#include <nitro/cps_soc.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

#include "game/cps.h"

extern int gCPS_StopMaintenance, gCpsNetworkState, gCpsStartMode;
extern u32 gGatewayIpAddress;
extern CpsSocket gCpsMaintenanceSocket;
extern u8 gCpsMaintenanceReceiveBuffer[], gCpsMaintenanceSendBuffer[];
extern CpsReassembly gIpFragments[CPS_REASSEMBLY_COUNT];
extern int (*gCpsLinkIsOnFunc)(void);
extern void (*gCpsScavengerCallback)(void);
extern void OS_Sleep(unsigned int delay);
extern void set_fixed_ip(void);
extern int dhcp_discover_server(void);
extern int dhcp_request_server(unsigned int *delay, int mode);
extern void reset_network_vars(int networkState);
extern void CPSi_SslPeriodical(int now);
extern void dhcp_release_server(void);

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
    state = 0;
    for (;;) {
        OS_Sleep(1000);
        if (gCPS_StopMaintenance) {
            break;
        }
        now = OS_GetTick() >> 16;
        if (gCpsLinkIsOnFunc()) {
            if (--countdown == 0) {
                if (gCpsStartMode & 1) {
                    if (state == 0) {
                        set_fixed_ip();
                        state = 1;
                    }
                } else {
                    switch (state) {
                    case 0:
                        if (firstDiscovery) {
                            gCpsNetworkState = 2;
                            firstDiscovery = 0;
                        }
                        if (!dhcp_discover_server() || !dhcp_request_server(&countdown, 0)) {
                            set_fixed_ip();
                            state = 3;
                        } else {
                            state = 1;
                        }
                        break;
                    case 1:
                        if (!dhcp_request_server(&countdown, 1)) {
                            if (countdown < 60) {
                                state = 2;
                            }
                        }
                        break;
                    case 2:
                        if (dhcp_request_server(&countdown, 2)) {
                            state = 1;
                        } else if (countdown < 60) {
                            reset_network_vars(3);
                            state = 0;
                            countdown = 1;
                            arpCountdown = 1;
                        }
                        break;
                    case 3: break;
                    }
                }
            }
        } else {
            reset_network_vars(1);
            state = 0;
            countdown = 1;
            arpCountdown = 1;
        }
        for (i = 0, cache = gArpCache; i < CPS_ARP_ENTRY_COUNT; cache++, i++) {
            if (cache->address) {
                if ((short)(now - cache->tick) > 957) {
                    cache->address = 0;
                }
            }
        }
        if (gGatewayIpAddress) {
            if (--arpCountdown == 0) {
                send_arprequest(gGatewayIpAddress);
                arpCountdown = 105;
            }
        }
        for (thread = gOsThreadInfo.list; thread; thread = thread->nextInList) {
            CpsSocket *socket = thread->socket;
            if (socket && socket->thread) {
                if (socket->state == CPS_STATE_SYN_RECEIVED && (int)(now - socket->connectTick) > 39) {
                    socket->state = CPS_STATE_LISTEN;
                    socket->remotePort = socket->setRemotePort;
                    socket->remoteAddress = socket->setRemoteAddress;
                } else if (socket->state == CPS_STATE_SYN_SENT && (int)(now - socket->connectTick) > 39) {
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
            if (entry->count && (int)(now - entry->tick) > 239) {
                gCpsFree(entry->buffer);
                entry->count = 0;
            }
        }
        CPSi_SslPeriodical(now);
        if (gCpsScavengerCallback) {
            gCpsScavengerCallback();
        }
    }
    if (!(gCpsStartMode & 1) && state != 3) {
        dhcp_release_server();
    }
    CPS_SocUnRegister();
}

