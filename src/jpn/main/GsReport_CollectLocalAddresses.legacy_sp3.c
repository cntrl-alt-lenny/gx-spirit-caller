typedef struct {
    char *h_name;
    char **h_aliases;
    unsigned short h_addrtype;
    unsigned short h_length;
    char **h_addr_list;
} HostEnt;
extern HostEnt *Gs_GetLocalHost(void);
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int gGsReportLocalIpCount;
extern unsigned int gGsReport_Ipv4Addresses[5];
void GsReport_CollectLocalAddresses(void) {
    HostEnt *host = Gs_GetLocalHost();
    if (host == 0) return;
    for (gGsReportLocalIpCount = 0; gGsReportLocalIpCount < 5; gGsReportLocalIpCount++) {
        char *address = host->h_addr_list[gGsReportLocalIpCount];
        if (address == 0) return;
        __memcpy(&gGsReport_Ipv4Addresses[gGsReportLocalIpCount], address, 4);
    }
}
