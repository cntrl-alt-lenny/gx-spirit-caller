typedef struct {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;
typedef struct { int x0; int socket; int buf; int size; } Stream;
typedef struct { int x0; Stream *stream; int x8; int xc; int x10; int ready; } Req;
typedef struct { unsigned char len; unsigned char family; unsigned short port; unsigned int addr; } Address;
extern int func_02045398(int a);
/* This caller passes one argument beyond the C definition. */
extern void *func_02054b88(int socket);
extern int func_02054d44(int socket, void *addr, int size);
/* This caller passes three arguments beyond the C definition. */
extern int func_02054e18(int domain, int type, int protocol);
extern int func_020551dc(void *self, int flag);
extern void func_02058560(int *self, int state, int flag);
extern void func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0, int a1, int a2);
extern hostent_0206ebe8_t *SOC_GetHostByName(char *name);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_02100d00[], data_02100d40[], data_02100d70[], data_02101008[], data_02101030[], data_02101064[], data_02101094[], data_021010b4[];
int func_0205fb14(int *self, Req *req) {
    Stream *s = req->stream;
    hostent_0206ebe8_t *host;
    int err;
    int socket;
    s->size = 0x1000;
    s->buf = func_02045398(s->size + 1);
    if (s->buf == 0) {
        func_0205ff4c(self, data_02100d40);
        return 1;
    }
    s->socket = func_02054e18(2, 1, 0);
    socket = s->socket;
    if (socket == -1) {
        func_0205ff60(self, 5, (int)data_02101008);
        func_02058560(self, 3, 1);
        return 3;
    }
    if (func_020551dc((void *)socket, 0) == 0) {
        func_0205ff60(self, 5, (int)data_02101030);
        func_02058560(self, 3, 1);
        return 3;
    }
    host = SOC_GetHostByName(data_02100d00);
    if (host == 0) {
        func_0205ff60(self, 5, (int)data_02101064);
        func_02058560(self, 3, 1);
        return 3;
    }
    Address addr = {0};
    addr.family = 2;
    addr.addr = **host->addr_list;
    if (addr.addr == 0) {
        func_020a6c60(data_02101094, data_02100d70, 0, 0x59);
    }
    addr.port = 0xcd74;
    if (func_02054d44(s->socket, &addr, 8) == -1) {
        err = (int)func_02054b88(s->socket);
        if (err != -6 && err != -26 && err != -76) {
            func_0205ff60(self, 5, (int)data_021010b4);
            func_02058560(self, 3, 1);
            return 3;
        }
    }
    req->ready = 1;
    return 0;
}




