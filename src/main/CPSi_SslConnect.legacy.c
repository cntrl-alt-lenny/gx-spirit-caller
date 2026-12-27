#include <nitro/cps_hash.h>

typedef struct {
    char pad_00[0x8];
    unsigned char field_8;
    char pad_09[3];
    void *field_c;
} A0Type_02074c74;

extern int CPSi_TcpConnectRaw(A0Type_02074c74 *self);
extern int ssl_connect_try(A0Type_02074c74 *a0);

int CPSi_SslConnect(A0Type_02074c74 *connection) {
    char *r4 = (char *)connection->field_c;
    if (connection->field_8 != 4) {
        if (CPSi_TcpConnectRaw(connection) != 0) {
            return 1;
        }
    }
    *(unsigned char *)(r4 + 0x455) = 0;
    *(int *)(r4 + 0x1d4) = 0;
    {
        void *p = r4 + 0x2ec;
        *(unsigned char *)(r4 + 0x454) = 0;
        CPSi_sha1_init(p);
    }
    CPSi_md5_init(r4 + 0x3a4);
    return ssl_connect_try(connection);
}
