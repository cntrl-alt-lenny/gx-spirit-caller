#include <nitro/os_sync.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u8 pad[8];
    u8 state;
    u8 pad9[0x23];
    u16 pending;
    u16 window;
    u32 pos;
    u32 sequence;
} Conn;

extern u16 data_0219ede8;
extern void send_tcp(void *data, u32 size, char *ctx, u32 flags, u32 unused);

static inline u32 minimum(u32 a, u32 b) {
    return b < a ? b : a;
}

int tcp_write_do(char *data, u32 remaining, Conn *ctx, int single) {
    u32 allowance = single ? 1 : ctx->pending;
    u32 timeout = ctx->sequence * 2 + 4;
    u32 last = ctx->sequence;
    u32 count;

    while (remaining != 0 && ctx->state == 4) {
        u32 current;

        count = ctx->window;
        if (count >= allowance) {
            count = allowance;
        }
        if (data_0219ede8 < count) {
            count = data_0219ede8;
        }
        if (!single) {
            count &= ~1U;
        }
        count = minimum(count, remaining);
        current = ctx->sequence;
        timeout += current - last;
        last = current;
        if (timeout-- == 0) {
            count = 0;
        }
        if (!count) {
            break;
        }
        allowance -= count;
        send_tcp(data, count, (char *)ctx, 0x18, 0);
        OS_YieldThread();
        data += count;
        remaining -= count;
    }
    return count;
}
