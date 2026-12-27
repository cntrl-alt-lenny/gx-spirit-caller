/* Stop checking the socket as soon as one test fails. */
typedef struct {
    unsigned short half_0;
    unsigned short half_2;
} A1_02072544_t;

typedef struct {
    unsigned char _pad_00[0x8];
    unsigned char byte8;
    unsigned char _pad_9[1];
    unsigned short half_a;
    unsigned char _pad_c[0xc];
    unsigned short half_18;
    unsigned char _pad_1a[2];
    unsigned int word_1c;
} A2_02072544_t;

typedef struct {
    unsigned char _pad_00[0xc];
    unsigned short half_c;
    unsigned short half_e;
} A0_02072544_t;

int check_socket(A0_02072544_t *header, A1_02072544_t *packet, A2_02072544_t *connection) {
    int result = 0;
    int stage3 = 0;
    int stage2 = 0;
    int stage1 = 0;

    if (connection->byte8 != 0xa && connection->byte8 != 0xb) {
        stage1 = 1;
    }
    if (stage1 != 0) {
        unsigned short h2 = packet->half_2;
        if (connection->half_a == (unsigned short)((h2 >> 8) | (h2 << 8))) {
            stage2 = 1;
        }
    }
    if (stage2 != 0) {
        unsigned short h0 = packet->half_0;
        if (connection->half_18 == (unsigned short)((h0 >> 8) | (h0 << 8))) {
            stage3 = 1;
        }
    }
    if (stage3 != 0) {
        unsigned short c = header->half_c;
        unsigned short e = header->half_e;
        if (connection->word_1c ==
            (((unsigned int)(unsigned short)((c >> 8) | (c << 8)) << 16) |
             (unsigned short)((e >> 8) | (e << 8)))) {
            result = 1;
        }
    }
    return result;
}
