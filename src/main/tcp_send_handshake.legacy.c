typedef struct {
    char pad_00[0x1c];
    int field_1c;
} func_02072398_t;

extern char gOsThreadInfo[];
extern char data_0219f178[];
extern int no_need_inq(int address);
extern void send_tcp(void *data, unsigned int size, func_02072398_t *ctx, unsigned int flags,
        unsigned int e);
extern int get_targetip(int address);
extern void send_arprequest(unsigned int ip);

void tcp_send_handshake(func_02072398_t *connection, int flags, int a2) {
    if (no_need_inq(connection->field_1c) == 0) {
        if (*(char **)(gOsThreadInfo + 4) == data_0219f178) {
            goto pathA;
        }
    }
    send_tcp(0, 0, connection, flags, a2);
    return;
pathA:
    send_arprequest(get_targetip(connection->field_1c));
}
