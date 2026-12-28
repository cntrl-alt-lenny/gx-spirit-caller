#include "../game/dwc_session.h"

/* DwcAp_ApplyDnsServers: hand the two DNS servers of the selected connection entry (0xc8 and 0xcc) to
 * SOC_SetResolverAddresses, which sets them. Not if the entry's own IP address, at 0xc0, starts with a byte
 * other than zero, or if the first server is all zero. The entries are 0x100 bytes apart. */
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);
extern unsigned int DwcAp_ReadIpv4Address(const unsigned char *p);
extern int SOC_SetResolverAddresses(unsigned int *pa, unsigned int *pb);

void DwcAp_ApplyDnsServers(DwcApWork *work) {
    DwcSettingsPage *page;
    unsigned int first, second;
    unsigned int side = work->networkKind;
    int sum;

    if (side < 6) {
        page = &work->pages[DwcAp_NormaliseNetworkKind(side)];
    } else {
        return;
    }
    sum = page->dns1[0] + page->dns1[1];
    sum = page->dns1[2] + sum + page->dns1[3];
    if (page->address[0] != 0) return;
    if (sum == 0) return;
    first = DwcAp_ReadIpv4Address(page->dns1);
    second = DwcAp_ReadIpv4Address(page->dns2);
    SOC_SetResolverAddresses(&first, &second);
}
