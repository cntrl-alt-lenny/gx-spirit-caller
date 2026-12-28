typedef struct {
    char *h_name;
    char **h_aliases;
    unsigned short h_addrtype;
    unsigned short h_length;
    char **h_addr_list;
} HostEnt;

extern HostEnt gGsLocalHost;
extern char *gGsLocalHostAddressList[2];
extern int gGsLocalHostAddress;
extern char *gGsLocalHostAliases[];
extern char gGsLocalHostName[];
extern unsigned int SOCL_GetHostID(void);
extern void SOC_U32to4U8(unsigned int v, unsigned char *dst);

HostEnt *Gs_GetLocalHost(void) {
    gGsLocalHost.h_name = gGsLocalHostName;
    gGsLocalHost.h_aliases = gGsLocalHostAliases;
    gGsLocalHost.h_addrtype = 2;
    gGsLocalHost.h_length = 0;
    gGsLocalHost.h_addr_list = gGsLocalHostAddressList;
    gGsLocalHostAddress = 0;
    SOC_U32to4U8(SOCL_GetHostID(), (unsigned char *)&gGsLocalHostAddress);
    if (gGsLocalHostAddress == 0) {
        return 0;
    }
    gGsLocalHostAddressList[0] = (char *)&gGsLocalHostAddress;
    gGsLocalHost.h_length = 4;
    gGsLocalHostAddressList[1] = 0;
    return &gGsLocalHost;
}
