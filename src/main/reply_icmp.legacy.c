extern int get_targetip(unsigned int address);
extern int inq_arpcache(int address);
extern void send_arprequest(int ip);
extern int calc_checksum(void *data, int size);
extern void send_ip(void *header, int length, int data, int size, unsigned int address,
        int protocol);

void reply_icmp(void *self, void *out, int length) {
    unsigned short hc = *(unsigned short *)((char *)self + 0xc);
    unsigned short he = *(unsigned short *)((char *)self + 0xe);
    unsigned short sc = (hc >> 8) | (hc << 8);
    unsigned short se = (he >> 8) | (he << 8);
    unsigned int combined = ((unsigned int)sc << 16) | se;
    int result;

    result = get_targetip(combined);
    if (result == 0) {
        return;
    }
    if (inq_arpcache(result) == 0) {
        send_arprequest(result);
        return;
    }
    {
        int v3;
        unsigned short hc2, he2, sc2, se2;
        unsigned int combined2;

        *(char *)out = 0;
        *(short *)((char *)out + 2) = 0;
        v3 = calc_checksum(out, length);
        v3 = (v3 >> 8) | (v3 << 8);
        *(short *)((char *)out + 2) = (short)v3;

        hc2 = *(unsigned short *)((char *)self + 0xc);
        he2 = *(unsigned short *)((char *)self + 0xe);
        sc2 = (hc2 >> 8) | (hc2 << 8);
        se2 = (he2 >> 8) | (he2 << 8);
        combined2 = ((unsigned int)sc2 << 16) | se2;
        send_ip(out, length, 0, 0, combined2, 1);
        return;
    }
}
