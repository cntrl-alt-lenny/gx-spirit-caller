typedef struct {
    unsigned char _pad_00[9];
    unsigned char f9;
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
extern void CPSi_SslConsume(int a, Conn *c);
extern void CPSi_SocConsumeRaw(int size, Conn *connection);

void CPS_SocConsume(int size) {
    Conn *c = gOsThreadInfo.ptr_4->f_a4;

    if (c == 0) {
        return;
    }
    if (c->f9 != 0) {
        CPSi_SslConsume(size, c);
    } else {
        CPSi_SocConsumeRaw(size, c);
    }
}
