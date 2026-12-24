typedef struct {
    char pad_00[0x1c];
    int field_1c;
} func_02072398_t;

extern char gOsThreadInfo[];
extern char data_0219f098[];
extern int no_need_inq(int x);
extern void send_tcp(int a, int b, void *c, int d, int e);
extern int get_targetip(int x);
extern void send_arprequest(unsigned int);

void tcp_send_handshake(func_02072398_t *a0, int a1, int a2) {
    if (no_need_inq(a0->field_1c) == 0) {
        if (*(char **)(gOsThreadInfo + 4) == data_0219f098) {
            goto pathA;
        }
    }
    send_tcp(0, 0, a0, a1, a2);
    return;
pathA:
    send_arprequest(get_targetip(a0->field_1c));
}
