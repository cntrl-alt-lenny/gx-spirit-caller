typedef struct {
    char pad[0xa4];
    int *f_a4;
} child_a4_t;

typedef struct {
    char pad[4];
    child_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;
struct S02074b90;
extern int CPSi_SslRead(int *a, struct S02074b90 *b);
extern int CPSi_TcpReadRaw(int *out, void *connection);
extern int udp_read_raw(int *out, void *connection);

int CPS_SocRead(int *out) {
    void *connection = gOsThreadInfo.ptr_4->f_a4;

    if (connection != 0) {
        if ((unsigned char)(*((unsigned char *)connection + 8) + 246) <= 1) {
            return udp_read_raw(out, connection);
        }
        if (*((unsigned char *)connection + 9) != 0) {
            return CPSi_SslRead(out, connection);
        }
        return CPSi_TcpReadRaw(out, connection);
    }
    *out = 0;
    return 0;
}
