#include "../game/gs_report_data.h"
#include "../game/peer_socket.h"
#include "../game/ipv4.h"
#include "../game/gs_local_host.h"

extern void *__memcpy(void *dst, const void *src, unsigned long n);
void GsReport_CollectLocalAddresses(void) {
    HostEntry *host = Gs_GetLocalHost();
    if (host == 0) {
        return;
    }
    for (gGsReportLocalIpCount = 0; gGsReportLocalIpCount < 5; gGsReportLocalIpCount++) {
        unsigned int *address = host->addresses[gGsReportLocalIpCount];
        if (address == 0) {
            return;
        }
        __memcpy(&gGsReport_Ipv4Addresses[gGsReportLocalIpCount], address, 4);
    }
}
