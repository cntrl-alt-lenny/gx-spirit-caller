/* Sends data in segments, within the peer's window and without waiting for its answers. With
 * `single` one byte at most. Returns the size of the last segment, 0 if it ended
 * without one, for example because the wait took too many steps. */
#include "../game/cps_data.h"
#include "../game/network_packets.h"
#include <nitro/os_sync.h>

#include "../game/cps.h"

static inline u32 minimum(u32 a, u32 b) {
    return b < a ? b : a;
}

int tcp_write_do(u8 *data, u32 remaining, CpsSocket *socket, int single) {
    u32 allowance = single ? 1 : socket->peerWindow;
    u32 timeout = socket->segmentCount * 2 + 4;
    u32 last = socket->segmentCount;
    u32 count;

    while (remaining != 0 && socket->state == CPS_STATE_ESTABLISHED) {
        u32 current;

        count = socket->peerMss;
        if (count >= allowance) {
            count = allowance;
        }
        if (gCpsMss < count) {
            count = gCpsMss;
        }
        if (!single) {
            count &= ~1U;
        }
        count = minimum(count, remaining);
        current = socket->segmentCount;
        timeout += current - last;
        last = current;
        if (timeout-- == 0) {
            count = 0;
        }
        if (!count) {
            break;
        }
        allowance -= count;
        send_tcp(data, count, socket, TCP_ACK | TCP_PSH, 0);
        OS_YieldThread();
        data += count;
        remaining -= count;
    }
    return count;
}
