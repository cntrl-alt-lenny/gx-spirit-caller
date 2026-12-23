typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Context {
    int sock, other, id, fc, state, f14, f18, f1c, retries, limit;
    u32 deadline, addr;
    u16 port;
    u8 f32, f33;
    int f34;
    void (*callback)(int, int, void *, int);
    int user;
} Context;
typedef struct { u8 zero, type; u16 port; u32 addr; } Address;
extern u8 data_0219e88c[];
/* The original consumes r0 from this call; the existing void definition drops that result. */
extern int func_02054ca0(int a, int b, int c, int d, unsigned char *e, int *f);
extern int func_02054f8c(int a0);
extern int func_020552bc(void);
extern void func_02064fd8(unsigned char *p, int len, int arg);
extern void func_02065714(int unused0);
extern void func_02065938(Context *p);
extern void func_02065a58(Context *p);
extern void func_02065e04(int key);
void func_0206551c(Context *p) {
    u8 source[8];
    int size = 8;
    Address address;
    int len;
    u8 *recv;
    int *sizep;
    if (p->state == 4) { func_02065e04((int)p); return; }
    while (p->sock != -1) {
        recv = source;
        sizep = &size;
        if (func_02054f8c(p->sock) == 0) break;
        len = func_02054ca0(p->sock, (int)data_0219e88c, 0x200, 0, recv, sizep);
        if (len == -1) break;
        func_02064fd8(data_0219e88c, len, (int)recv);
        if (p->state == 4) break;
    }
    if (p->state == 0 || p->state == 2) {
        if ((u32)func_020552bc() > p->deadline) {
            if (p->retries > p->limit) {
                p->callback(2, -1, 0, p->user);
                func_02065714(p->id);
            } else {
                p->retries++;
                if (p->state == 0) func_02065a58(p);
                else func_02065938(p);
            }
        }
    }
    if (p->state == 3) {
        if ((u32)func_020552bc() > p->deadline) {
            if (p->other == -1) {
                address.type = 2;
                address.port = ((p->port >> 8) & 0xff) | ((p->port << 8) & 0xff00);
                address.addr = p->addr;
                p->callback(0, p->sock, &address, p->user);
                p->sock = -1;
            }
            func_02065714(p->id);
        }
    }
    if (p->state == 1) {
        if ((u32)func_020552bc() > p->deadline) {
            p->callback(1, -1, 0, p->user);
            func_02065714(p->id);
        }
    }
}


