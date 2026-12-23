/* CPSi_SslListen: connection thread. Reset the receive state, wait for a
 * connection, serve it, then start again with the original port and address.
 * The epilogue after the endless loop (0x02074e4c) is unreachable. */
#include <nitro/cps_hash.h>

typedef struct {
    char pad0[0x1d4];
    int f1d4;
    char pad1d8[0x2ec - 0x1d8];
    unsigned int f2ec[0x2e];
    unsigned int f3a4[0x2c];
    unsigned char f454;
    unsigned char f455;
} State;

typedef struct {
    char pad0[0xc];
    State *state;
    char pad10[8];
    unsigned short f18;
    unsigned short f1a;
    int f1c;
    int f20;
} Conn;

extern void CPSi_TcpShutdownRaw(void *self);
extern void CPSi_TcpListenRaw(void *self);
extern int ssl_listen_try(void *self);

void CPSi_SslListen(Conn *conn) {
    State *state = conn->state;

    for (;;) {
        CPSi_TcpListenRaw(conn);
        state->f455 = 0;
        state->f1d4 = 0;
        state->f454 = 1;
        CPSi_sha1_init(state->f2ec);
        CPSi_md5_init(state->f3a4);
        if (ssl_listen_try(conn) == 0) {
            state->f455 = 8;
            return;
        }
        CPSi_TcpShutdownRaw(conn);
        conn->f18 = conn->f1a;
        conn->f1c = conn->f20;
    }
}
