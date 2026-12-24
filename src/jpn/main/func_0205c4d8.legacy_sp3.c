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

extern int func_0205d648(void *arg0, int junk, item_t **out);
extern void Gpi_SetErrorString(void *p, char *msg);
extern void Gpi_SetError(void *arg0, int a, void *s);
extern int func_02054e18(int a, int b, int c);
extern int func_020551dc(int fd, int flag);
extern void func_0205c8b4(int fd);
extern int func_02054d44(int fd, sa_t *sa, int len);
extern int func_02054b88(int fd);
extern void Gpi_QueueError(void *arg0, int a, int b);

extern char data_02100ae8[];
extern char data_02100b04[];
extern char data_02100b2c[];
extern char data_02100b60[];

int func_0205c4d8(void *arg0, req_t *req) {
    sa_t sa;
    item_t *item;
    int r;

    if (!func_0205d648(arg0, (int)req->key, &item)) {
        Gpi_SetErrorString(arg0, data_02100ae8);
        return 3;
    }
    req->fd = func_02054e18(2, 1, 0);
    if (req->fd == -1) {
        Gpi_SetError(arg0, 5, data_02100b04);
        Gpi_QueueError(arg0, 3, 0);
        return 3;
    }
    if (!func_020551dc(req->fd, 0)) {
        Gpi_SetError(arg0, 5, data_02100b2c);
        Gpi_QueueError(arg0, 3, 0);
        return 3;
    }
    func_0205c8b4(req->fd);
    int *p = (int *)&sa;
    p[0] = 0;
    p[1] = 0;
    sa.family = 2;
    sa.addr = item->f_8->f_10;
    sa.port = item->f_8->f_14;
    if (func_02054d44(req->fd, &sa, 8) == -1) {
        r = func_02054b88(req->fd);
        if (r != -6 && r != -26 && r != -76) {
            Gpi_SetError(arg0, 5, data_02100b60);
            Gpi_QueueError(arg0, 3, 1);
            return 3;
        }
    }
    req->state = 0x67;
    return 0;
}
