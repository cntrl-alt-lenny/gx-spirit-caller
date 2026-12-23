typedef struct {
    char *h_name;
    char **h_aliases;
    unsigned short h_addrtype;
    unsigned short h_length;
    char **h_addr_list;
} HostEnt;

extern HostEnt data_0219e3f4;
extern char *data_0219e418[2];
extern int data_0219e404;
extern char *data_0219e3ec[];
extern char data_020ffb24[];
extern int SOCL_GetHostID(void);
extern void SOC_U32to4U8(unsigned int v, unsigned char *dst);

HostEnt *func_02054ed0(void) {
    data_0219e3f4.h_name = data_020ffb24;
    data_0219e3f4.h_aliases = data_0219e3ec;
    data_0219e3f4.h_addrtype = 2;
    data_0219e3f4.h_length = 0;
    data_0219e3f4.h_addr_list = data_0219e418;
    data_0219e404 = 0;
    SOC_U32to4U8(SOCL_GetHostID(), (unsigned char *)&data_0219e404);
    if (data_0219e404 == 0) {
        return 0;
    }
    data_0219e418[0] = (char *)&data_0219e404;
    data_0219e3f4.h_length = 4;
    data_0219e418[1] = 0;
    return &data_0219e3f4;
}
