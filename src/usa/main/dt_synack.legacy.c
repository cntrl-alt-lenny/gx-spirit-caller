#include <nitro/os_sync.h>

typedef struct {
    unsigned short half_0;
    unsigned short half_2;
} A1_02072544_t;

typedef struct {
    unsigned char _pad_00[8];
    unsigned char byte8;
    unsigned char _pad_9[1];
    unsigned short half_a;
    unsigned char _pad_c[12];
    unsigned short half_18;
    unsigned char _pad_1a[2];
    unsigned int word_1c;
} A2_02072544_t;

typedef struct {
    unsigned char _pad_00[12];
    unsigned short half_c;
    unsigned short half_e;
} A0_02072544_t;

typedef struct {
    char _pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;

extern A2_02072544_t *find_socket(A0_02072544_t *header, A1_02072544_t *packet);
extern void tcp_send_rst(void *header, void *packet, void *base, int d);
extern void parse_mss(unsigned char *packet, void *connection);
extern void tck_send_ack(int connection, int b);

static inline unsigned short Swap16(int value) {
    return (value >> 8) | (value << 8);
}

static inline unsigned int Read32(unsigned short *p) {
    return (Swap16(p[0]) << 16) | Swap16(p[1]);
}

void dt_synack(A0_02072544_t *header, unsigned short *packet, void *arg) {
    unsigned char *c = (unsigned char *)find_socket(header, (A1_02072544_t *)packet);

    if (c == 0 || c[8] != 2) {
        tcp_send_rst(header, packet, arg, 0);
        return;
    }
    OS_YieldThread();
    *(unsigned int *)(c + 0x24) = Read32(packet + 2) + 1;
    *(unsigned int *)(c + 0x30) = Read32(packet + 4);
    *(unsigned short *)(c + 0x2c) = Swap16(packet[7]);
    parse_mss((unsigned char *)packet, c);
    tck_send_ack((int)c, 0);
    c[8] = 4;
    if (*(int *)(c + 4) == 1) {
        *(int *)(c + 4) = 0;
        OS_WakeupThreadDirect(*(ctx_020919d8_t **)c);
    }
}
