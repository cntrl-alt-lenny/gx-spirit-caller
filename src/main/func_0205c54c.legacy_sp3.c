typedef struct {
    char _pad0[0x10];
    int f_10;
    int f_14;
} inner_t;

typedef struct {
    char _pad0[0x8];
    inner_t *f_8;
} item_t;

typedef struct {
    int state;
    char _pad0[4];
    int fd;
    void *key;
} req_t;

typedef struct {
    char len;
    char family;
    short port;
    int addr;
} sa_t;

extern int func_0205d6bc(void *pp, int val, item_t **out);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_SetError(void *context, int error, void *message);
extern int Gs_OpenSocket(int a, int b, int c);
extern int func_02055250(int self, int flag);
extern void func_0205c928(int fd);
extern int func_02054db8(int sock, sa_t *addr, int len);
extern int Gs_GetSocketError(int fd);
extern void Gpi_QueueError(void *context, int a, int kind);

extern char data_02100bc8[];
extern char data_02100be4[];
extern char data_02100c0c[];
extern char data_02100c40[];

int func_0205c54c(void *arg0, req_t *req) {
    sa_t sa;
    item_t *item;
    int r;

    if (!func_0205d6bc(arg0, (int)req->key, &item)) {
        Gpi_SetErrorString(arg0, data_02100bc8);
        return 3;
    }
    req->fd = Gs_OpenSocket(2, 1, 0);
    if (req->fd == -1) {
        Gpi_SetError(arg0, 5, data_02100be4);
        Gpi_QueueError(arg0, 3, 0);
        return 3;
    }
    if (!func_02055250(req->fd, 0)) {
        Gpi_SetError(arg0, 5, data_02100c0c);
        Gpi_QueueError(arg0, 3, 0);
        return 3;
    }
    func_0205c928(req->fd);
    int *p = (int *)&sa;
    p[0] = 0;
    p[1] = 0;
    sa.family = 2;
    sa.addr = item->f_8->f_10;
    sa.port = item->f_8->f_14;
    if (func_02054db8(req->fd, &sa, 8) == -1) {
        r = Gs_GetSocketError(req->fd);
        if (r != -6 && r != -26 && r != -76) {
            Gpi_SetError(arg0, 5, data_02100c40);
            Gpi_QueueError(arg0, 3, 1);
            return 3;
        }
    }
    req->state = 0x67;
    return 0;
}
