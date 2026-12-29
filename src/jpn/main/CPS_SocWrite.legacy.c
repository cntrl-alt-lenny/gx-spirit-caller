/* CPS_SocWrite: drain the pending-bytes buffer of the connection held by
 * gOsThreadInfo: send through CPSi_SocWrite2, then slide any unsent tail down. */
#include <runtime/string.h>

typedef struct {
    unsigned char _pad_00[0x5c];
    unsigned char *buf;
    unsigned int len;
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
extern int CPSi_SocWrite2(unsigned char *first, int firstSize, unsigned char *second,
        int secondSize);

unsigned int CPS_SocWrite(unsigned char *data, int size) {
    Conn *c = gOsThreadInfo.ptr_4->f_a4;
    unsigned int sent;
    unsigned int len;

    if (c != 0) {
        if (c->len != 0) {
            sent = CPSi_SocWrite2(c->buf, c->len, data, size);
            len = c->len;
            if (sent >= len) {
                c->len = 0;
                return sent - len;
            }
            memmove(c->buf, c->buf + sent, len - sent);
            c->len = c->len - sent;
            return 0;
        }
        return CPSi_SocWrite2(data, size, 0, 0);
    }
    return 0;
}
