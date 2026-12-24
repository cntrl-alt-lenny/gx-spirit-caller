/* CPSi_SocWrite2: dispatch on gOsThreadInfo.ptr_4->f_a4->field_08:
 *  10 -> send_udp(a,b,r4) if b!=0; send_udp(c,d,r4) if d!=0; result=b+d
 *  11 -> send_ping(a,b,r4) if b!=0; send_ping(c,d,r4) if d!=0; result=b+d
 *  else -> result = field_09 ? CPSi_SslWrite2(a,b,c,d,r4) : CPSi_TcpWrite2Raw(a,b,c,d,r4)
 * Then: if data_0219ede0 flag byte != 0, return 0; else return result.
 * NULL r4 also returns 0 (shared with the flag-byte early-out).
 *
 * Same gOsThreadInfo.ptr_4->f_a4 chain as CPS_SocDup/CPS_SetUdpCallback.
 */

typedef struct {
    unsigned char _pad_00[8];
    unsigned char field_08;
    unsigned char field_09;
} obj_020704e8_t;

typedef struct {
    unsigned char    _pad_00[0xa4];
    obj_020704e8_t   *f_a4;
} intermediate_020704e8_t;

typedef struct {
    unsigned char             _pad_00[4];
    intermediate_020704e8_t  *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;
extern unsigned char data_0219ede0;

extern void send_udp(int x, int y, obj_020704e8_t *r4);
extern void send_ping(int x, int y, obj_020704e8_t *r4);
extern int  CPSi_SslWrite2(int a, int b, int c, int d, obj_020704e8_t *r4);
extern int  CPSi_TcpWrite2Raw(int a, int b, int c, int d, obj_020704e8_t *r4);

int CPSi_SocWrite2(int a, int b, int c, int d) {
    obj_020704e8_t *r4;
    int result;

    r4 = gOsThreadInfo.ptr_4->f_a4;
    if (r4 == 0) {
        goto ret0;
    }

    if (r4->field_08 == 10) {
        if (b != 0) {
            send_udp(a, b, r4);
        }
        if (d != 0) {
            send_udp(c, d, r4);
        }
        result = b + d;
    } else if (r4->field_08 == 11) {
        if (b != 0) {
            send_ping(a, b, r4);
        }
        if (d != 0) {
            send_ping(c, d, r4);
        }
        result = b + d;
    } else {
        if (r4->field_09 != 0) {
            result = CPSi_SslWrite2(a, b, c, d, r4);
        } else {
            result = CPSi_TcpWrite2Raw(a, b, c, d, r4);
        }
    }

    if (data_0219ede0 != 0) {
        goto ret0;
    }
    return result;

ret0:
    return 0;
}
