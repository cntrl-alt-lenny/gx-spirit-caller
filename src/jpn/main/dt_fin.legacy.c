#include <nitro/os_sync.h>

extern void *find_socket(int header, int packet);
extern void tck_send_ack(void *connection, int b);
extern void tck_send_finack(void *connection, int b);
extern void  tcp_send_rst(int header, int packet, int base, int d);

void dt_fin(int header, int packet, int size) {
    char *ptr = (char *)find_socket(header, packet);

    if (ptr == 0) {
        return;
    }

    switch (*(unsigned char *)(ptr + 0x8)) {
    case 7:
        *(int *)(ptr + 0x24) += 1;
        tck_send_ack(ptr, 0);
        *(unsigned char *)(ptr + 0x8) = 9;
        break;
    case 8:
        *(int *)(ptr + 0x24) += 1;
        tck_send_ack(ptr, 0);
        *(unsigned char *)(ptr + 0x8) = 0;
        if (*(int *)(ptr + 0x4) == 2) {
            *(int *)(ptr + 0x4) = 0;
            OS_WakeupThreadDirect(*(void **)ptr);
        }
        break;
    case 4:
        *(int *)(ptr + 0x24) += 1;
        tck_send_finack(ptr, 0);
        *(unsigned char *)(ptr + 0x8) = 6;
        break;
    default:
        tcp_send_rst(header, packet, size, 0);
        break;
    }
}
