static inline void clear_addr(void *p) { int *dst = p; dst[0] = 0; dst[1] = 0; }
typedef struct { unsigned char b[8]; } SockAddr;
typedef struct { char *name; char **aliases; unsigned short addrtype, length; unsigned int **addr_list; } Host;
typedef struct { char pad0[0x10c]; int mode; char pad1[0xc4]; int sock; int state; char pad2[0x28]; int listener; int port; } Owner;
typedef struct { int f[5]; int active; } Node;
extern int Gs_OpenSocket(int unused0, int unused1, int unused2);
extern int func_020551dc(void *self, int flag);
extern int func_02054d88(int sock, SockAddr *addr, unsigned char len);
extern int func_02054d28(int sock, int backlog);
extern int func_02054bbc(int a, unsigned char *b, int *c);
extern int func_02054d44(int sock, SockAddr *addr, unsigned char len);
extern int Gs_GetSocketError(int unused0);
extern void Gpi_SetError(int *context, int error, int message);
extern void Gpi_QueueError(Owner **context, int a, int kind);
extern Host *SOC_GetHostByName(char *name);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_02100230[], data_021002d0[], data_02100504[], data_0210052c[], data_02100560[], data_02100588[], data_021005b4[], data_021005e4[], data_02100618[], data_02100638[];
#define FAIL(msg) { Gpi_SetError((int *)pp, 5, (int)msg); Gpi_QueueError(pp, 3, 1); return 3; }
int func_02059928(Owner **pp, Node *node) {
    Owner *ctx = *pp;
    SockAddr addr;
    int size;
    Host *host;
    int error; int socket;
    if (ctx->mode == 0) {
        ctx->listener = Gs_OpenSocket(2, 1, 0);
        socket = ctx->listener;
        if (socket == -1) FAIL(data_02100504)
        if (func_020551dc((void *)socket, 0) == 0) FAIL(data_0210052c)
        clear_addr(&addr);
        addr.b[1] = 2;
        if (func_02054d88(ctx->listener, &addr, 8) == -1) FAIL(data_02100560)
        if (func_02054d28(ctx->listener, 5) == -1) FAIL(data_02100588)
        size = 8;
        if (func_02054bbc(ctx->listener, addr.b, &size) == -1) FAIL(data_021005b4)
        ctx->port = *(unsigned short *)&addr.b[2];
    } else {
        ctx->listener = -1;
        ctx->port = 0;
    }
    ctx->sock = Gs_OpenSocket(2, 1, 0);
    socket = ctx->sock;
    if (socket == -1) FAIL(data_02100504)
    if (func_020551dc((void *)socket, 0) == 0) FAIL(data_0210052c)
    host = SOC_GetHostByName(data_02100230);
    if (host == 0) FAIL(data_021005e4)
    clear_addr(&addr);
    addr.b[1] = 2;
    *((unsigned int *)&addr + 1) = **host->addr_list;
    if (*((unsigned int *)&addr + 1) == 0) Assert_Fail(data_02100618, data_021002d0, 0, 0x90);
    *(unsigned short *)&addr.b[2] = 0xcc74;
    if (func_02054d44(ctx->sock, &addr, 8) == -1) {
        error = Gs_GetSocketError(ctx->sock);
        if (error != -6 && error != -26 && error != -76) FAIL(data_02100638)
    }
    node->active = 1;
    ctx->state = 1;
    return 0;
}






