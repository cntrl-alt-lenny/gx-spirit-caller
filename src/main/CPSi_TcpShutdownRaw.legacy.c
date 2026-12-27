/* CPSi_TcpShutdownRaw: run OS_YieldThread, then dispatch on self->field_8: 3 or
 * 4 re-arms via tck_send_finack (setting field_8=7); any other non-zero
 * value runs tck_send_ack; zero does nothing further. */
#include <nitro/os_sync.h>

typedef struct {
    unsigned char _pad_00[0x8];
    unsigned char field_8;
} Self_02070c84_t;

extern void tck_send_finack(Self_02070c84_t *connection, int code);
extern void tck_send_ack(Self_02070c84_t *connection, int code);

void CPSi_TcpShutdownRaw(Self_02070c84_t *self) {
    unsigned char v;

    OS_YieldThread();
    v = self->field_8;
    if (v == 3 || v == 4) {
        tck_send_finack(self, 0x19);
        self->field_8 = 7;
    } else if (v != 0) {
        tck_send_ack(self, 0x1a);
    }
}
