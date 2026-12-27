#include <nitro/os_irq.h>
#include <runtime/string.h>

typedef unsigned char u8;
struct S0980 {
    char _pad0[0x8];
    u8 f_8;
    char _pad1[0x33];
    int f_3c;
    int f_40;
    int f_44;
};
extern void tck_send_ack(struct S0980 *connection, int code);

void CPSi_SocConsumeRaw(int size, struct S0980 *connection) {
    int saved = OS_DisableIrq();
    int cur = connection->f_44;
    int cond = 0;

    if (cur == connection->f_3c) {
        if (size != 0) {
            cond = 1;
        }
    }
    if ((unsigned)size >= (unsigned)cur) {
        connection->f_44 = 0;
    } else {
        int base = connection->f_40;

        cur -= size;
        connection->f_44 = cur;
        memmove((void *)base, (void *)(base + size), cur);
    }
    OS_RestoreIrq(saved);
    if (connection->f_8 == 0xa) {
        return;
    }
    if (connection->f_8 == 0xb) {
        return;
    }
    if (connection->f_44 != 0 && cond == 0) {
        return;
    }
    tck_send_ack(connection, 0x1b);
}
