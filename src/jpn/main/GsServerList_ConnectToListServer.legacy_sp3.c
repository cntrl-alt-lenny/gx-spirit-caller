#include <runtime/stdio.h>
#include <runtime/string.h>

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;

struct Ctx {
    char pad0[0xc];
    signed char name[0x4a4];
    int sock;
};

struct BytePair {
    u8 bytes[2];
};

struct SockAddr {
    u8 len;
    u8 family;
    u16 port;
    int addr;
};

extern const char *data_0219ebf0;
extern char data_02101d1c[];

extern int func_0206b184(const signed char *s, unsigned int divisor);
extern int func_02054b98(int a);
extern hostent_0206ebe8_t *SOC_GetHostByName(char *name);
extern int Gs_OpenSocket(int unused0, int unused1, int unused2);
extern int func_02054d44(int sock, struct SockAddr *addr, int len);
extern int Gs_CloseSocket(int socket);

int GsServerList_ConnectToListServer(struct Ctx *ctx) {
    struct SockAddr sa;
    char buf[0x80];
    struct BytePair *dst;
    const struct BytePair *src;
    int hash;
    hostent_0206ebe8_t *he;

    hash = func_0206b184(ctx->name, 0x14);
    if (data_0219ebf0 != 0) {
        strcpy(buf, data_0219ebf0);
    } else {
        sprintf(buf, data_02101d1c, ctx->name, hash);
    }
    sa.family = 2;
    sa.port = 0xee70;
    sa.addr = func_02054b98((int)buf);
    if (sa.addr == -1) {
        he = SOC_GetHostByName(buf);
        if (he == 0) {
            return 2;
        }
        dst = (struct BytePair *)&sa.addr;
        src = (const struct BytePair *)*he->addr_list;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    if (ctx->sock == -1) {
        ctx->sock = Gs_OpenSocket(2, 1, 0);
        if (ctx->sock == -1) {
            return 1;
        }
    }
    if (func_02054d44(ctx->sock, &sa, 8) == 0) {
        return 0;
    }
    Gs_CloseSocket(ctx->sock);
    ctx->sock = -1;
    return 3;
}
