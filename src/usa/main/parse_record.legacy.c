/* Wait for a complete five-byte header before processing the record. */
typedef struct {
    char pad[0x454];
    unsigned char f_454;
    unsigned char f_455;
} Ctx;

extern unsigned char *CPSi_TcpReadRaw(int *out, void *connection);
extern void CPSi_SocConsumeRaw(int size, void *connection);
extern void *(*gCpsAlloc)(int);
extern void (*gCpsFree)(void *);
extern int tcp_read_raw_nbytes(void *dst, int b, void *conn);
extern void client_hello_v2(void *ctx, void *p);
extern void update_digest(void *context, void *data, int size);
extern void parse_record_in_buf(void *ctx, void *packet);

int parse_record(void *param0) {
    Ctx *ctx = *(Ctx **)((char *)param0 + 0xc);
    unsigned int buf;
    unsigned char *p;
    void *r6;

    for (;;) {
        p = CPSi_TcpReadRaw((int *)&buf, param0);
        if (buf == 0) {
            ctx->f_455 = 9;
            return 9;
        }
        if (buf >= 5) {
            break;
        }
    }
    if (p[0] == 0x80) {
        if (ctx->f_454 == 0) {
            goto err9;
        }
        if (ctx->f_455 != 0) {
            goto err9;
        }
        buf = p[1];
        CPSi_SocConsumeRaw(2, param0);
        r6 = gCpsAlloc(buf);
        if (r6 == 0) {
            ctx->f_455 = 9;
            return 9;
        }
        if (tcp_read_raw_nbytes(r6, buf, param0) == 0 && *(unsigned char *)r6 == 1) {
            client_hello_v2(ctx, (char *)r6 + 1);
        } else {
            ctx->f_455 = 9;
        }
        update_digest(ctx, r6, buf);
        gCpsFree(r6);
        goto final;
    err9:
        ctx->f_455 = 9;
        goto final;
    } else {
        buf = (p[3] << 8) + p[4] + 5;
        if (buf > 0x4805) {
            ctx->f_455 = 9;
            return 9;
        }
        r6 = gCpsAlloc(buf);
        if (r6 == 0) {
            ctx->f_455 = 9;
            return 9;
        }
        if (tcp_read_raw_nbytes(r6, buf, param0) != 0) {
            gCpsFree(r6);
            ctx->f_455 = 9;
            return 9;
        }
        parse_record_in_buf(ctx, r6);
    }
final:
    return ctx->f_455;
}
