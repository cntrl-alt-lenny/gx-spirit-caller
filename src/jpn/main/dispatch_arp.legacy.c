extern int maccmp(const unsigned short *left, const unsigned short *right);
extern void reg_arprequest(void *address, unsigned int ip, int create);
extern void reply_arp(char *);
extern unsigned int gOwnIpAddress;
extern unsigned short data_0219ee4c[];
extern unsigned char data_0219ede4;

void dispatch_arp(char *p, unsigned int size) {
    unsigned short op, a, b, c, d;
    unsigned int src, dst;
    int same, target;

    if (size < 0x1c) {
        return;
    }
    if (maccmp((unsigned short *)(p + 8), data_0219ee4c) == 0) {
        return;
    }
    if (gOwnIpAddress == 0) {
        return;
    }
    if (*(unsigned short *)p != 0x100) {
        return;
    }
    if (*(unsigned short *)(p + 2) != 8) {
        return;
    }
    if (*(unsigned short *)(p + 4) != 0x406) {
        return;
    }
    op = *(unsigned short *)(p + 6);
    op = (op >> 8) | (op << 8);
    if (op != 1 && op != 2) {
        return;
    }
    a = *(unsigned short *)(p + 0xe);
    b = *(unsigned short *)(p + 0x10);
    a = (a >> 8) | (a << 8);
    b = (b >> 8) | (b << 8);
    src = ((unsigned int)a << 16) | b;
    c = *(unsigned short *)(p + 0x18);
    d = *(unsigned short *)(p + 0x1a);
    c = (c >> 8) | (c << 8);
    d = (d >> 8) | (d << 8);
    dst = ((unsigned int)c << 16) | d;
    same = src == gOwnIpAddress;
    target = gOwnIpAddress == dst;
    if (!same) {
        reg_arprequest(p + 8, src, target);
    }
    if (op == 1 && target) {
        reply_arp(p);
        return;
    }
    if (op == 2 && target && same) {
        data_0219ede4 = 1;
    }
}
