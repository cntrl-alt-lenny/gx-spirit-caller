extern int SOCL_Accept(void *socket, unsigned short *port, unsigned int *address);

int SOC_Accept(void *socket, void *dst) {
    unsigned short t0;
    unsigned int t1;
    int result = SOCL_Accept(socket, &t0, &t1);
    if (result >= 0) {
        *(unsigned short *)((char *)dst + 0x2) =
            ((t0 >> 8) & 0xff) | ((t0 << 8) & 0xff00);
        *(unsigned int *)((char *)dst + 0x4) =
            ((t1 >> 24) & 0xff) | ((t1 >> 8) & 0xff00)
            | ((t1 << 8) & 0xff0000) | ((t1 << 24) & 0xff000000);
    }
    return result;
}
