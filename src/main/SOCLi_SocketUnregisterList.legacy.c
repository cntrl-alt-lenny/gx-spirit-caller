extern int *SOCLi_SocketGetNextPtr(int self, void *target);

typedef struct {
    char _pad[0x7c];
    int f_7c;
} state_0206e530_t;

int *SOCLi_SocketUnregisterList(int x, state_0206e530_t *p) {
    int *r = SOCLi_SocketGetNextPtr(x, p);

    if (r != 0) {
        *r = p->f_7c;
    }
    return r;
}
