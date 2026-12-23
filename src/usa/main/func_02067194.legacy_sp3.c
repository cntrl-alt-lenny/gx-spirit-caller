typedef struct {
    char *h_name;
    char **h_aliases;
    unsigned short h_addrtype;
    unsigned short h_length;
    char **h_addr_list;
} HostEnt;
extern HostEnt *func_02054ed0(void);
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int data_0219ea8c;
extern unsigned int data_0219ea90[5];
void func_02067194(void) {
    HostEnt *host = func_02054ed0();
    if (host == 0) return;
    for (data_0219ea8c = 0; data_0219ea8c < 5; data_0219ea8c++) {
        char *address = host->h_addr_list[data_0219ea8c];
        if (address == 0) return;
        __memcpy(&data_0219ea90[data_0219ea8c], address, 4);
    }
}
