/* CPS_SocGetLength: status of the connection held by gOsThreadInfo. */
typedef struct {
    unsigned char _pad_00[8];
    unsigned char f8;
    unsigned char f9;
    unsigned char _pad_0a[0x44 - 0xa];
    int f44;
} Conn;

typedef struct {
    char pad[0xa4];
    Conn *f_a4;
} Mid;

typedef struct {
    char pad[4];
    Mid *ptr_4;
} Root;

extern Root gOsThreadInfo;
extern int CPSi_SslGetLength(Conn *connection);

int CPS_SocGetLength(void) {
    Conn *c = gOsThreadInfo.ptr_4->f_a4;
    int r;

    if (c != 0) {
        if (c->f9 != 0) {
            return CPSi_SslGetLength(c);
        }
        r = c->f44;
        if (r != 0 || c->f8 == 4 || (unsigned char)(c->f8 + 246) <= 1) {
            return r;
        }
        return -1;
    }
    return 0;
}
