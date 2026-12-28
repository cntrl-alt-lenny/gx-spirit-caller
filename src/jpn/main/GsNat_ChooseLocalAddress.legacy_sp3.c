typedef struct {
    char *h_name;
    char **h_aliases;
    unsigned short h_addrtype;
    unsigned short h_length;
    char **h_addr_list;
} HostEnt;
extern HostEnt *Gs_GetLocalHost(void);
extern int Gs_IsPrivateIpv4Address(unsigned int *addr);

unsigned int GsNat_ChooseLocalAddress(void) {
    int i;
    HostEnt *host;
    int result = 0;
    unsigned int *addr;
    host = Gs_GetLocalHost();
    if (host == 0) return result;
    for (i = 0; ; i++) {
        addr = (unsigned int *)host->h_addr_list[i];
        if (addr == 0) break;
        if (*addr != 0x0100007f) {
            result = *addr;
            if (Gs_IsPrivateIpv4Address(addr) != 0) return result;
        }
    }
    return result;
}



