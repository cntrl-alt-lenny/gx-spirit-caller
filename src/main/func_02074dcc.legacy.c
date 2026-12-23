/* func_02074dcc: connection thread. Reset the receive state, wait for a
 * connection, serve it, then start again with the original port and address.
 * The epilogue after the endless loop (0x02074e4c) is unreachable. */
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

extern void func_02070c84(void *self);
extern void func_02070ec4(void *self);
extern int func_02074e58(void *self);
extern void func_02077f8c(unsigned int *self);
extern void func_020785cc(unsigned int *self);

void func_02074dcc(Conn *conn) {
    State *state = conn->state;

    for (;;) {
        func_02070ec4(conn);
        state->f455 = 0;
        state->f1d4 = 0;
        state->f454 = 1;
        func_020785cc(state->f2ec);
        func_02077f8c(state->f3a4);
        if (func_02074e58(conn) == 0) {
            state->f455 = 8;
            return;
        }
        func_02070c84(conn);
        conn->f18 = conn->f1a;
        conn->f1c = conn->f20;
    }
}
