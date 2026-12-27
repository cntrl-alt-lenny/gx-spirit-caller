typedef struct {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;
typedef struct { int x0; int socket; char *buf; int size; } Stream;
typedef struct { int x0; Stream *stream; int x8; int xc; int x10; int ready; } Req;
typedef struct { unsigned char len; unsigned char family; unsigned short port; unsigned int addr; } Address;
extern void *GsMem_Alloc(int size);
extern int Gs_GetSocketError(int socket);
extern int func_02054db8(int sock, void *addr, int len);
extern int Gs_OpenSocket(int domain, int type, int protocol);
extern int func_02055250(void *self, int flag);
extern void Gpi_QueueError(int *context, int state, int kind);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_SetError(int *context, int error, int message);
extern hostent_0206ebe8_t *SOC_GetHostByName(char *name);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100de0[], data_02100e20[], data_02100e50[], data_021010e8[], data_02101110[], data_02101144[], data_02101174[], data_02101194[];
int func_0205fb88(int *self, Req *req) {
    Stream *s = req->stream;
    hostent_0206ebe8_t *host;
    int err;
    int socket;
    s->size = 0x1000;
    s->buf = GsMem_Alloc(s->size + 1);
    if (s->buf == 0) {
        Gpi_SetErrorString(self, data_02100e20);
        return 1;
    }
    s->socket = Gs_OpenSocket(2, 1, 0);
    socket = s->socket;
    if (socket == -1) {
        Gpi_SetError(self, 5, (int)data_021010e8);
        Gpi_QueueError(self, 3, 1);
        return 3;
    }
    if (func_02055250((void *)socket, 0) == 0) {
        Gpi_SetError(self, 5, (int)data_02101110);
        Gpi_QueueError(self, 3, 1);
        return 3;
    }
    host = SOC_GetHostByName(data_02100de0);
    if (host == 0) {
        Gpi_SetError(self, 5, (int)data_02101144);
        Gpi_QueueError(self, 3, 1);
        return 3;
    }
    Address addr = {0};
    addr.family = 2;
    addr.addr = **host->addr_list;
    if (addr.addr == 0) {
        Assert_Fail(data_02101174, data_02100e50, 0, 0x59);
    }
    addr.port = 0xcd74;
    if (func_02054db8(s->socket, &addr, 8) == -1) {
        err = Gs_GetSocketError(s->socket);
        if (err != -6 && err != -26 && err != -76) {
            Gpi_SetError(self, 5, (int)data_02101194);
            Gpi_QueueError(self, 3, 1);
            return 3;
        }
    }
    req->ready = 1;
    return 0;
}




