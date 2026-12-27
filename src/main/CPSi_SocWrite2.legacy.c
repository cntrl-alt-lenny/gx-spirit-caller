/* Send the two spans separately for datagrams and together for a stream. */
typedef struct {
    unsigned char _pad_00[8];
    unsigned char field_08;
    unsigned char field_09;
} obj_020704e8_t;

typedef struct {
    unsigned char _pad_00[0xa4];
    obj_020704e8_t *f_a4;
} intermediate_020704e8_t;

typedef struct {
    unsigned char _pad_00[4];
    intermediate_020704e8_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;
extern unsigned char data_0219eec0;
extern void send_udp(int data, int size, obj_020704e8_t *ctx);
extern void send_ping(int data, int size, obj_020704e8_t *ctx);
extern int CPSi_SslWrite2(int a, int b, int c, int d, obj_020704e8_t *conn);
extern int CPSi_TcpWrite2Raw(int first, int firstSize, int second, int secondSize,
        obj_020704e8_t *connection);

int CPSi_SocWrite2(int first, int firstSize, int second, int secondSize) {
    obj_020704e8_t *r4;
    int result;

    r4 = gOsThreadInfo.ptr_4->f_a4;
    if (r4 == 0) {
        goto ret0;
    }
    if (r4->field_08 == 10) {
        if (firstSize != 0) {
            send_udp(first, firstSize, r4);
        }
        if (secondSize != 0) {
            send_udp(second, secondSize, r4);
        }
        result = firstSize + secondSize;
    } else if (r4->field_08 == 11) {
        if (firstSize != 0) {
            send_ping(first, firstSize, r4);
        }
        if (secondSize != 0) {
            send_ping(second, secondSize, r4);
        }
        result = firstSize + secondSize;
    } else {
        if (r4->field_09 != 0) {
            result = CPSi_SslWrite2(first, firstSize, second, secondSize, r4);
        } else {
            result = CPSi_TcpWrite2Raw(first, firstSize, second, secondSize, r4);
        }
    }
    if (data_0219eec0 != 0) {
        goto ret0;
    }
    return result;
ret0:
    return 0;
}
