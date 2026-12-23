typedef struct {
    char          *name;
    char         **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;

extern char data_0219ecdc[];
extern hostent_0206ebe8_t data_0219ec84;
extern unsigned int *data_0219ec7c[2];
extern unsigned int data_0219ec70;
extern unsigned int func_0206e210(void *arg0);
extern void func_02094500(void *p, int b, int c);
extern void func_020a69a0(void *dst, void *src, int n);

hostent_0206ebe8_t *func_0206eb74(char *name) {
    unsigned int addr = func_0206e210(name);
    unsigned int net;

    if (addr == 0) {
        return 0;
    }
    func_02094500(data_0219ecdc, 0, 0x101);
    func_020a69a0(data_0219ecdc, name, 0x101);
    net = ((addr >> 24) & 0xff) | ((addr >> 8) & 0xff00) | ((addr << 8) & 0xff0000) | ((addr << 24) & 0xff000000);
    data_0219ec84.name = data_0219ecdc;
    data_0219ec84.aliases = 0;
    data_0219ec84.addrtype = 2;
    data_0219ec84.length = 4;
    data_0219ec84.addr_list = data_0219ec7c;
    data_0219ec7c[0] = &data_0219ec70;
    data_0219ec7c[1] = 0;
    data_0219ec70 = net;
    return &data_0219ec84;
}
