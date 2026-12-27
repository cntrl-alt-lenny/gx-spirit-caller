typedef unsigned int u32;
typedef struct {
    unsigned char pad[8];
    unsigned char state;
    unsigned char pad9[0x1f];
    u32 sent;
    unsigned short pending;
    unsigned short pad2e;
    u32 position;
    u32 field34;
} Conn;

extern void *(*gCpsAlloc)(int);
extern int (*gCpsFree)(void *);
/* The original reads each table entry again after writing its high byte. */
extern volatile unsigned short data_02101de4[];
extern int date2sec(void);
extern void set_random(unsigned char *dst, int len);
extern void func_02094688(void *src, void *dst, int n);
extern void find_session_from_IP(void *param0, int param1, int param2);
extern int CPSi_TcpWrite2Raw(int first, u32 firstSize, int second, int secondSize,
        Conn *connection);
extern void update_digest(char *context, const void *data, int size);

int send_client_hello(Conn *arg) {
    unsigned char *ctx = *(unsigned char **)((char *)arg + 0xc);
    unsigned char *buf = gCpsAlloc(0x98);
    unsigned char *p;
    unsigned int time;
    unsigned int i;
    int len;
    int n;

    if (buf == 0) {
        ctx[0x455] = 9;
        return 9;
    }
    p = buf + 9;
    p[0] = 3;
    p[1] = 0;
    time = date2sec();
    ctx[0x34] = time >> 24;
    ctx[0x35] = time >> 16;
    ctx[0x36] = time >> 8;
    ctx[0x37] = time;
    set_random(ctx + 0x38, 0x1c);
    func_02094688(ctx + 0x34, p + 2, 0x20);
    find_session_from_IP(ctx, *(int *)((char *)arg + 0x1c), *(unsigned short *)((char *)arg +
        0x18));
    if (ctx[0x30] == 0) {
        p[0x22] = 0;
        p += 0x23;
    } else {
        p[0x22] = 0x20;
        func_02094688(ctx + 0x74, p + 0x23, 0x20);
        p += 0x43;
    }
    *p++ = 0;
    *p++ = 4;
    for (i = 0; i < 2; i++) {
        *p++ = data_02101de4[i] >> 8;
        *p++ = data_02101de4[i];
    }
    *p++ = 1;
    *p++ = 0;
    len = p - buf - 5;
    n = len - 4;
    buf[0] = 0x16;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = len >> 8;
    buf[4] = len;
    buf[5] = 1;
    buf[6] = n >> 16;
    buf[7] = n >> 8;
    buf[8] = n;
    CPSi_TcpWrite2Raw((int)buf, len + 5, 0, 0, arg);
    update_digest((char *)ctx, buf + 5, len);
    return gCpsFree(buf);
}
