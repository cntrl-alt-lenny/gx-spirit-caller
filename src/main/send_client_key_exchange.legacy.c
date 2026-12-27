typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u8 start[0x455];
    u8 state;
    u8 pad[0x3e];
    u8 modulus[0x100];
    int size;
    u8 exponent[8];
    int exponent_size;
} Context;

typedef struct {
    u8 pad[0xc];
    Context *ctx;
} Conn;

extern void *(*gCpsAlloc)(int);
extern void (*gCpsFree)(void *);
extern void set_random(unsigned char *dst, int len);
extern void func_02094688(const void *src, void *dst, int n);
extern void CPSi_big_from_char(unsigned short *out, unsigned char *in, int length, int capacity);
extern int enter_computebound(void);
extern void exit_computebound(int id);
extern void CPSi_big_power(u16 *out, u16 *base, u16 *exp, int count, u16 *mod);
extern int CPSi_TcpWrite2Raw(int first, u32 firstSize, int second, int secondSize,
        Conn *connection);
extern void update_digest(char *context, const void *data, int size);

void send_client_key_exchange(Conn *conn) {
    Context *ctx = conn->ctx;
    u16 *work;
    u16 *exp;
    u16 *mod;
    int i;
    u16 *in;
    int count;
    int saved;
    u8 *packet, *dst;
    u8 *input;
    int size;

    ctx->start[0] = 3;
    ctx->start[1] = 0;
    set_random(ctx->start + 2, 0x2e);
    size = ctx->size;
    count = (size * 2) / 2;
    input = gCpsAlloc(size);
    if (input == 0) {
        ctx->state = 9;
        return;
    }
    input[0] = 0;
    input[1] = 2;
    set_random(input + 2, size - 0x33);
    input[size - 0x31] = 0;
    func_02094688(ctx, input + size - 0x30, 0x30);
    work = gCpsAlloc(count * 8);
    if (work == 0) {
        gCpsFree(input);
        ctx->state = 9;
        return;
    }
    in = work + count;
    exp = in + count;
    mod = exp + count;
    CPSi_big_from_char(in, input, size, count);
    CPSi_big_from_char(exp, ctx->exponent, ctx->exponent_size, count);
    CPSi_big_from_char(mod, ctx->modulus, size, count);
    saved = enter_computebound();
    CPSi_big_power(work, in, exp, count, mod);
    exit_computebound(saved);
    packet = gCpsAlloc(size + 0x49);
    if (packet == 0) {
        gCpsFree(input);
        gCpsFree(work);
        ctx->state = 9;
        return;
    }
    packet[0] = 0x16;
    packet[1] = 3;
    packet[2] = 0;
    packet[3] = (size + 4) >> 8;
    packet[4] = size + 4;
    packet[5] = 0x10;
    packet[6] = size >> 16;
    packet[7] = size >> 8;
    packet[8] = size;
    dst = packet + 9;
    if (size & 1) {
        *dst++ = work[size / 2];
    }
    for (i = size / 2 - 1; i >= 0; i--) {
        *dst++ = work[i] >> 8;
        *dst++ = work[i];
    }
    CPSi_TcpWrite2Raw((int)packet, size + 9, 0, 0, conn);
    update_digest((char *)ctx, packet + 5, size + 4);
    gCpsFree(packet);
    gCpsFree(work);
    gCpsFree(input);
}
