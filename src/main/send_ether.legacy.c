extern int is_multicast(int address);
extern int get_targetip(int address);
extern int inq_arpcache(int address);
extern int arprequest(int value);
extern void func_02094688(void *dst, void *src, int n);
extern void send_packet(void *packet, void *size, int extra, int extraSize);

extern char data_0219ef2c[];

void send_ether(void *a0, void *a1, int a2, int a3, int a4, unsigned short a5) {
    unsigned char *base = (unsigned char *)a0;
    unsigned short swapped = (unsigned short)((a5 >> 8) | (a5 << 8));
    int r;

    *(unsigned short *)(base - 2) = swapped;

    if (is_multicast(a4) != 0) {
        goto cc0;
    }

    {
        int eb0 = get_targetip(a4);
        if (eb0 == 0) {
            return;
        }
        r = inq_arpcache(eb0);
        if (r == 0) {
            r = arprequest(eb0);
        }
        if (r == 0) {
            return;
        }
        func_02094688((void *)r, base - 0xe, 6);
        goto cf0;
    }

cc0:
    base[-14] = 1;
    base[-13] = 0;
    base[-12] = 0x5e;
    base[-11] = (unsigned char)(((unsigned int)a4 >> 16) & 0x7f);
    base[-10] = (unsigned char)((unsigned int)a4 >> 8);
    base[-9] = (unsigned char)a4;

cf0:
    func_02094688(data_0219ef2c, base - 8, 6);
    send_packet(base - 0xe, (char *)a1 + 0xe, a2, a3);
}
