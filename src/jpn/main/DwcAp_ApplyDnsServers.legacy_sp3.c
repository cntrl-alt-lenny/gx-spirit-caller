/* DwcAp_ApplyDnsServers: hand the two DNS servers of the selected connection entry (0xc8 and 0xcc) to
 * SOC_SetResolverAddresses, which sets them. Not if the entry's own IP address, at 0xc0, starts with a byte
 * other than zero, or if the first server is all zero. The entries are 0x100 bytes apart. */
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);
extern unsigned int DwcAp_ReadIpv4Address(const unsigned char *p);
extern int SOC_SetResolverAddresses(unsigned int *pa, unsigned int *pb);

void DwcAp_ApplyDnsServers(unsigned char *p) {
    unsigned int first, second;
    unsigned int side = p[0xd0d];
    int sum;

    if (side < 6) {
        p += DwcAp_NormaliseNetworkKind(side) << 8;
    } else {
        return;
    }
    sum = p[0xc8] + p[0xc9];
    sum = p[0xca] + sum + p[0xcb];
    if (p[0xc0] != 0) return;
    if (sum == 0) return;
    first = DwcAp_ReadIpv4Address(p + 0xc8);
    second = DwcAp_ReadIpv4Address(p + 0xcc);
    SOC_SetResolverAddresses(&first, &second);
}
