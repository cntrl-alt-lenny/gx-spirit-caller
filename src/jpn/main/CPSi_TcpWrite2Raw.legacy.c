#include <nitro/os_time.h>

typedef unsigned int u32;
typedef struct {
    unsigned char pad[8];
    unsigned char state;
    unsigned char pad9[0x1f];
    u32 sent;
    unsigned short pending;
    unsigned short pad2e;
    u32 position;
    u32 field34;
} Conn;

extern int tcp_write_do2(int a, int b, int c, int d, int e, int f);
extern void func_02074374(void);
extern int (*data_0219ee34)(void);

int CPSi_TcpWrite2Raw(int first, u32 firstSize, int second, int secondSize, Conn *connection) {
    int total = 0;
    int delta;
    int idle = 0;
    int last;
    int start;

    connection->field34 = 0;
    last = (u32)(OS_GetTick() >> 16);
    while (data_0219ee34() && firstSize != 0 && connection->state == 4 &&
        (int)((u32)(OS_GetTick() >> 16) - last) < 159) {
        u32 oldsent = connection->sent;

        tcp_write_do2(first, firstSize, second, secondSize, (int)connection, idle);
        start = (u32)(OS_GetTick() >> 16);
        do {
            func_02074374();
        } while (data_0219ee34() && connection->state == 4 &&
            connection->sent != connection->position && (int)((u32)(OS_GetTick() >> 16) -
            start) < 15 && (!idle || connection->pending == 0));
        delta = connection->position - oldsent;
        total += delta;
        if (delta != 0) {
            last = (u32)(OS_GetTick() >> 16);
        }
        connection->sent = connection->position;
        if (connection->state == 4 && connection->pending == 0 && delta == 0) {
            if (idle == 0) {
                start = (u32)(OS_GetTick() >> 16);
                while (data_0219ee34() && (int)((u32)(OS_GetTick() >> 16) - start) < 15) {
                    func_02074374();
                    if (connection->pending != 0) {
                        break;
                    }
                }
                if (connection->pending == 0) {
                    idle = 1;
                }
            }
        } else {
            idle = 0;
        }
        if (delta < firstSize) {
            first += delta;
            firstSize -= delta;
        } else {
            u32 n = delta - firstSize;

            first = second + n;
            firstSize = secondSize - n;
            second = 0;
            secondSize = 0;
        }
    }
    return total;
}
