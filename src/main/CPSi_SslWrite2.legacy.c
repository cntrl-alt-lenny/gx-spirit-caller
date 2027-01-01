#include "game/secure_session.h"
#include "game/cps.h"

#define RECORD_HEADER_SIZE 5
#define RECORD_DIGEST_MAX 20
#define RECORD_DATA_MAX 2895
#define RECORD_APPLICATION_DATA 23

/* Sends two blocks, one after the other, as encrypted records of SSL 3.0. Returns how many bytes of
 * them went out. */
int CPSi_SslWrite2(u8 *data, u32 size, u8 *data2, int size2, CpsSocket *conn) {
    CpsSsl *ctx = conn->ssl;
    int total = 0;
    u8 *buf;
    int remaining = size + size2;
    int chunk;

    do {
        if (remaining > RECORD_DATA_MAX) {
            chunk = RECORD_DATA_MAX;
        } else {
            chunk = remaining;
        }
        buf = gCpsAlloc(chunk + RECORD_HEADER_SIZE + RECORD_DIGEST_MAX);
        u32 first;
        int second;
        u32 len;

        if (!buf) {
            break;
        }
        first = size >= (u32)chunk ? (u32)chunk : size;
        second = chunk - first;
        MI_CpuCopyBytes(data, buf + RECORD_HEADER_SIZE, first);
        data += first;
        size -= first;
        MI_CpuCopyBytes(data2, buf + RECORD_HEADER_SIZE + first, second);
        data2 += second;
        buf[0] = RECORD_APPLICATION_DATA;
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
