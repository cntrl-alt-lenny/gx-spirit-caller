extern int SOCLi_ReadUdpBuffer(void *socket, int dst, int size, unsigned short *tag,
        unsigned int *value,
    int flags);
extern int SOCLi_ReadBuffer(void *self, int u1, int u2, unsigned short *port, unsigned int *addr,
    int flags);
extern int SOCLi_ConsumeBuffer(void *self);

int SOCLi_ReadAndConsumeBuffer(void *self, int u1, int u2, unsigned short *port, unsigned int *addr,
    int a6, int flags) {
    char *p64 = *(char **)((char *)self + 0x64);
    signed char saved;
    int gate;
    int ret;

    gate = (flags & 2) && (p64 != 0);
    if (gate) {
        saved = *(signed char *)(p64 + 0xfe);
        *(signed char *)(p64 + 0xfe) = 1;
    }
    if (*(signed char *)((char *)self + 0x73) == 1) {
        ret = SOCLi_ReadUdpBuffer(self, u1, u2, port, addr, a6);
    } else {
        ret = SOCLi_ReadBuffer(self, u1, u2, port, addr, a6);
        if (ret >= 0) {
            SOCLi_ConsumeBuffer(self);
        }
    }
    if (gate) {
        *(signed char *)(p64 + 0xfe) = saved;
    }
    return ret;
}
