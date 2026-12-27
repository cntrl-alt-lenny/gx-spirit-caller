extern int SOCLi_ExecReadCommand(char *socket, int a, int b, unsigned short *port,
        unsigned int *addr);
extern int SOCLi_CopyCPSBuffer(void *socket, int buffer, int size, unsigned short *port,
        unsigned int *address);

int SOCLi_ReadBuffer(char *s, int a, int b, unsigned short *port, unsigned int *addr, int flags) {
    int r;

    if (*(signed char *)(s + 0x73) == 4) {
        return SOCLi_ExecReadCommand(s, a, b, port, addr);
    }
    r = SOCLi_CopyCPSBuffer(s, a, b, port, addr);
    if (r != -6) {
        return r;
    }
    if (!(flags & 1)) {
        return r;
    }
    return SOCLi_ExecReadCommand(s, a, b, port, addr);
}
