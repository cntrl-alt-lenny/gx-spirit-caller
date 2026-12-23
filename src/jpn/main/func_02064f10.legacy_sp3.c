typedef struct {
    unsigned int s_addr;
} inaddr_02064f84_t;

extern char data_021014a8[];
extern char data_021014b0[];
extern char data_021014b4[];
extern int data_0219e848;
extern char data_0219e84c[2][0x16];
extern char *func_0206e704(inaddr_02064f84_t a);
extern int func_020a9698(char *buf, const char *fmt, ...);

char *func_02064f10(unsigned int addr, int port, char *buf) {
    inaddr_02064f84_t in;
    int idx;

    if (buf == 0) {
        idx = data_0219e848 ^ 1;
        buf = data_0219e84c[idx];
        data_0219e848 = idx;
    }
    if (addr != 0) {
        in.s_addr = addr;
        if (port != 0) {
            func_020a9698(buf, data_021014a8, func_0206e704(in), port);
        } else {
            func_020a9698(buf, data_021014b0, func_0206e704(in));
        }
    } else if (port == 0) {
        buf[0] = 0;
    } else {
        func_020a9698(buf, data_021014b4, port);
    }
    return buf;
}
