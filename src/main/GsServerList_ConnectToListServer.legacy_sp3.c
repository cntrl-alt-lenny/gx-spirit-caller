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

extern const char *gGsListServerHostOverride;
extern char gGsServerListHostFormat[];

extern int GsServerList_HashName(const signed char *s, unsigned int divisor);
extern int Gs_ParseIpv4Address(char *text);
extern hostent_0206ebe8_t *SOC_GetHostByName(char *name);
extern int Gs_OpenSocket(int unused0, int unused1, int unused2);
extern int Gs_ConnectSocket(int sock, struct SockAddr *addr, unsigned char len);
extern int Gs_CloseSocket(int socket);

int GsServerList_ConnectToListServer(struct Ctx *ctx) {
    struct SockAddr sa;
    char buf[0x80];
    struct BytePair *dst;
    const struct BytePair *src;
    int hash;
    hostent_0206ebe8_t *he;

    hash = GsServerList_HashName(ctx->name, 0x14);
    if (gGsListServerHostOverride != 0) {
        strcpy(buf, gGsListServerHostOverride);
    } else {
        sprintf(buf, gGsServerListHostFormat, ctx->name, hash);
    }
    sa.family = 2;
    sa.port = 0xee70;
    sa.addr = Gs_ParseIpv4Address(buf);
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
    if (Gs_ConnectSocket(ctx->sock, &sa, 8) == 0) {
        return 0;
    }
    Gs_CloseSocket(ctx->sock);
    ctx->sock = -1;
    return 3;
}
