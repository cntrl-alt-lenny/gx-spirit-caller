#include "../game/dwc_session.h"

extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);
extern unsigned int DwcAp_ReadIpv4Address(const unsigned char *p);
extern unsigned DwcAp_MakeSubnetMask(int n);

extern unsigned char gDwcApSocketSettingsDefaults[0x58];       /* the settings to start from */

/* Fills the socket settings: the template, the caller's memory functions and, for a saved
 * connection, its addresses. */
void DwcAp_BuildSocketSettings(DwcApContext *context, DwcApWork *work,
                               DwcApSocketSettings *out) {
    DwcSettingsPage *page;
    unsigned int kind;

    MI_CpuCopyBytes(gDwcApSocketSettingsDefaults, out, sizeof(DwcApSocketSettings));
    out->alloc = context->alloc;
    out->free = context->free;

    kind = work->networkKind;
    if (kind >= 6) {
        return;
    }

    kind = DwcAp_NormaliseNetworkKind(kind);
    page = &work->pages[kind];

    if (page->address[0] != 0) {
        out->isAutoAddress = 0;
        out->address = DwcAp_ReadIpv4Address(page->address);
        out->subnetMask = DwcAp_MakeSubnetMask(page->subnetBits);
        out->gateway = DwcAp_ReadIpv4Address(page->gateway);
        out->dns1 = DwcAp_ReadIpv4Address(page->dns1);
        out->dns2 = DwcAp_ReadIpv4Address(page->dns2);
    } else {
        out->isAutoAddress = 1;
        out->address = 0;
        out->subnetMask = 0;
        out->gateway = 0;
        out->dns1 = 0;
        out->dns2 = 0;
    }
}
