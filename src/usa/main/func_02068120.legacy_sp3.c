typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u8 kind, flags; u16 port; int addr; } Address;
extern void GsQuery_AppendServer(int *, int *);
extern int Gs_GetMilliseconds(void);
extern int Gs_SendDatagram(int sock, void *buf, int len, int flags, Address *to, int tolen);
extern void *__memcpy(void *, const void *, unsigned long);
extern u8 data_02101c48[];
extern u8 data_02101c58[];
void func_02068120(u8 *o, u8 *n) {
    u8 buf[260];
    Address a;
    int i, len;
    GsQuery_AppendServer((int *)(o + 8), (int *)n);
    *(int *)(n + 0x1c) = Gs_GetMilliseconds();
    a.flags = 2;
    if (n[0x14] & 0x20) return;
    if (*(int *)o == 1) {
        buf[0] = 0xfe; buf[1] = 0xfd; buf[2] = 0;
        __memcpy(buf + 3, n + 0x1c, 4);
        if (n[0x14] & 4) {
            buf[7] = *(int *)(o + 0x40);
            for (i = 0; i < *(int *)(o + 0x40); i++) buf[i + 8] = (o + i)[0x2c];
            buf[*(int *)(o + 0x40) + 8] = 0;
            buf[*(int *)(o + 0x40) + 9] = 0;
            len = *(int *)(o + 0x40) + 10;
        } else {
            buf[7] = 0xff; buf[8] = 0xff; buf[9] = 0xff;
            len = 10;
        }
    } else if (n[0x14] & 4) {
        __memcpy(buf, data_02101c48, 13);
        len = 13;
    } else {
        __memcpy(buf, data_02101c58, 8);
        len = 8;
    }
    if (*(int *)n == *(int *)(o + 0x28) && (n[0x15] & 2)) {
        a.addr = *(int *)(n + 8); a.port = *(u16 *)(n + 0xc);
    } else {
        a.addr = *(int *)n; a.port = *(u16 *)(n + 4);
    }
    Gs_SendDatagram(*(int *)(o + 0x20), buf, len, 0, &a, 8);
}
