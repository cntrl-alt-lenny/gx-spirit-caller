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

extern const char *data_0219ecd0;
extern char data_02101dfc[];

extern int func_0206b1f8(const signed char *s, unsigned int divisor);
extern char *func_020aadf8(char *dst, const char *src);
extern int func_020a978c(char *dst, const char *fmt, ...);
extern int func_02054c0c(int a);
extern hostent_0206ebe8_t *func_0206ebe8(char *name);
extern int func_02054e8c(int unused0, int unused1, int unused2);
extern int func_02054db8(int sock, struct SockAddr *sa, int n);
extern int func_02054e70(int unused0);

int func_0206b0c4(struct Ctx *ctx) {
    struct SockAddr sa;
    char buf[0x80];
    struct BytePair *dst;
    const struct BytePair *src;
    int hash;
    hostent_0206ebe8_t *he;

    hash = func_0206b1f8(ctx->name, 0x14);
    if (data_0219ecd0 != 0) {
        func_020aadf8(buf, data_0219ecd0);
    } else {
        func_020a978c(buf, data_02101dfc, ctx->name, hash);
    }
    sa.family = 2;
    sa.port = 0xee70;
    sa.addr = func_02054c0c((int)buf);
    if (sa.addr == -1) {
        he = func_0206ebe8(buf);
        if (he == 0) {
            return 2;
        }
        dst = (struct BytePair *)&sa.addr;
        src = (const struct BytePair *)*he->addr_list;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    if (ctx->sock == -1) {
        ctx->sock = func_02054e8c(2, 1, 0);
        if (ctx->sock == -1) {
            return 1;
        }
    }
    if (func_02054db8(ctx->sock, &sa, 8) == 0) {
        return 0;
    }
    func_02054e70(ctx->sock);
    ctx->sock = -1;
    return 3;
}
