#include "../game/cps.h"

extern int CPSi_TcpWrite2Raw(u8 *first, u32 firstSize, u8 *second, int secondSize, CpsSocket *socket);

int CPSi_SslWrite2(u8 *a, u32 n, u8 *b, int m, CpsSocket *conn) {
    CpsSsl *ctx = conn->ssl;
    int total = 0;
    u8 *buf;
    int remaining = n + m;
    int chunk;

    do {
        if (remaining > 0xb4f) {
            chunk = 0xb4f;
        } else {
            chunk = remaining;
        }
        buf = gCpsAlloc(chunk + 0x19);
        u32 first;
        int second;
        u32 len;

        if (!buf) {
            break;
        }
        first = n >= (u32)chunk ? (u32)chunk : n;
        second = chunk - first;
        MI_CpuCopyBytes(a, buf + 5, first);
        a += first;
        n -= first;
        MI_CpuCopyBytes(b, buf + 5 + first, second);
        b += second;
        buf[0] = 0x17;
        buf[1] = 3;
        buf[2] = 0;
        buf[3] = chunk >> 8;
        buf[4] = chunk;
        len = make_ciphertext(ctx, buf);
        if (CPSi_TcpWrite2Raw(buf, len, 0, 0, conn) < len) {
            chunk = 0;
        }
        gCpsFree(buf);
        total += chunk;
        remaining -= chunk;
        if (remaining == 0) {
            break;
        }
    } while (chunk != 0);
    return total;
}
