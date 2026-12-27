extern char gOsThreadInfo[];
extern unsigned short data_0219edec;
extern int calc_checksum_do(int a, int b, int sum);
extern int invert_checksum(unsigned short sum);
extern void send_ip(void *header, int length, int data, int size, int address, int protocol);

void send_ping(int data, int size, void *ctx) {
    void *obj = *(void **)((char *)ctx + 0x4c);
    char *p = (char *)obj + 0x22;
    unsigned short counter;
    int r1;
    int r3;
    int hi;

    *(unsigned short *)(p + 0x0) = 8;
    *(unsigned short *)(p + 0x4) = *(int *)(gOsThreadInfo + 4);
    *(unsigned short *)(p + 0x2) = 0;

    counter = data_0219edec;
    *(unsigned short *)((char *)ctx + 0xa) = counter;
    data_0219edec = data_0219edec + 1;
    *(unsigned short *)(p + 0x6) = counter;

    r1 = calc_checksum_do((int)p, 8, 0);
    r3 = invert_checksum(calc_checksum_do(data, size, r1));
    hi = r3 >> 8;
    *(unsigned short *)(p + 0x2) = hi | (r3 << 8);

    send_ip(p, 8, data, size, *(int *)((char *)ctx + 0x1c), 1);
}
