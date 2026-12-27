#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Ctx {
    u8 pad0[0x1d4];
    void *f1d4;
    u8 pad1d8[0x10c];
    u8 f2e4[8];
    u8 pad2ec[0x168];
    u8 f454;
    u8 state;
    u8 f456;
    u8 pad457[0x3cd];
    u8 *f824;
    u32 f828;
    u32 f82c;
} Ctx;

extern void (*gCpsFree)(void *);
extern void update_digest(char *context, const void *data, int size);
extern int make_plaintext(char *ctx, u8 *packet);
extern int rcv_finished(void *param0, void *param1);
extern void rcv_client_key_exchange(void *self, int b);
extern void client_hello(Ctx *c, unsigned char *p);
extern void rcv_server_hello(Ctx *self, u8 *data);
extern void rcv_certificate(Ctx *c, u8 *p);

void parse_record_in_buf(Ctx *ctx, u8 *packet) {
    u8 *p;
    u32 type;
    u32 length;
    u32 size;

    if (ctx->state == 9) {
        gCpsFree(packet);
        return;
    }
    length = (packet[3] << 8) + packet[4] + 5;
    type = packet[0];
    if (((u8)(ctx->state + 0xf9) <= 1 && type != 21) || (type == 21 && length > 7)) {
        length = make_plaintext((char *)ctx, packet);
    }
    p = packet + 5;
    length -= 5;
    switch (type) {
    case 20:
        if (ctx->f1d4 == 0) {
            ctx->state = 9;
        } else {
            MI_CpuFill8(ctx->f2e4, 0, 8);
            ctx->state = 7;
        }
        break;
    case 21:
        if (p[0] == 2) {
            ctx->state = 9;
        }
        break;
    case 22:
        do {
            int subtype = p[0];

            size = (p[1] << 16) + (p[2] << 8) + p[3];
            p += 4;
            switch (subtype) {
            case 1:
                if (ctx->f454 != 0 && ctx->state == 0) {
                    client_hello(ctx, p);
                }
                break;
            case 16:
                rcv_client_key_exchange(ctx, (int)p);
                break;
            case 2:
                rcv_server_hello(ctx, p);
                break;
            case 11:
                rcv_certificate(ctx, p);
                break;
            case 14:
                ctx->state = 4;
                break;
            case 20:
                rcv_finished(ctx, p);
                break;
            default:
                ctx->state = 9;
                break;
            }
            update_digest((char *)ctx, p - 4, size + 4);
            p += size;
            length -= size + 4;
        } while (length != 0 && ctx->state != 9);
        break;
    case 23:
        ctx->f824 = packet;
        ctx->f82c = 5;
        ctx->f828 = length + 5;
        ctx->f456 = 1;
        return;
    default:
        ctx->state = 9;
        break;
    }
    gCpsFree(packet);
}
